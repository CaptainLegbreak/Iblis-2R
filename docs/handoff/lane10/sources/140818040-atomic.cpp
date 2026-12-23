#include <atomic>
struct Tag_140818040 {};
inline void* operator new(unsigned long long, void* pPlace, Tag_140818040) noexcept { return pPlace; }
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct StringData_1407E6080
{
    void* pVtbl;                // 0x00
    std::atomic<int> nRefs;        // 0x08
    int nUnknown0C;             // 0x0C
    int nLength;                // 0x10: length in the low 30 bits, a negative value keeps the text on the heap
    char unk0x14[0x0C];
    union
    {
        char* pHeap;            // 0x20
        char aInline[8];        // 0x20
    };

    char* GetText()
    {
        return nLength >= 0 ? aInline : pHeap;
    }
};

struct String_1407E6080
{
    StringData_1407E6080* pData;

    char* GetText()
    {
        return pData ? pData->GetText() : nullptr;
    }
    bool IsEmpty()
    {
        char* szText = GetText();
        return !szText || !*szText;
    }
};

struct StringView_1407E6080
{
    const char* pText;          // 0x00
    unsigned int nLength;       // 0x08
};

static __forceinline bool Same(String_1407E6080* pString, const StringView_1407E6080* pView)
{
    unsigned int nLength = pView->nLength;
    if (nLength && !pString->IsEmpty())
    {
        if ((pString->pData->nLength & 0x3FFFFFFF) != nLength)
            return false;
        if (memcmp(pString->GetText(), pView->pText, nLength) != 0)
            return false;
        return true;
    }
    bool bEmpty = pString->IsEmpty();
    bool bViewEmpty = nLength == 0;
    return bEmpty == bViewEmpty;
}

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it

// The block of a counted text: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct Text_140818040
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                    // 0x08
    int nUnknown0C;                         // 0x0C
    int nFlags;                             // 0x10
    int nUnknown14[3];                      // 0x14
    union
    {
        char szLocal[8];                    // 0x20
        const char* pExternal;
    };
    const char* Data() const { return nFlags < 0 ? pExternal : szLocal; }
    unsigned int Length() const { return nFlags & 0x3FFFFFFF; }
};

struct String_140818040
{
    Text_140818040* pText;                  // 0x00
};

struct Index_140818040
{
    unsigned int nValue;                    // 0x00
    Index_140818040() {}
    Index_140818040(unsigned int n) : nValue(n) {}
};
struct Invalid_140818040
{
    unsigned int nValue;                    // 0x00
};
extern Invalid_140818040 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is a one-member class; the compiler reads it again at every compare

struct View_140818040
{
    const char* pData;                      // 0x00
    unsigned int nLength;                   // 0x08
};

// A piece of text and the block that holds it.
struct Name_140818040
{
    View_140818040 tView;                   // 0x00
    Text_140818040* pOwner;                 // 0x10

    Name_140818040(const String_140818040& tText)
    {
        Text_140818040* pText = tText.pText;
        if (pText)
        {
            tView.nLength = pText->Length();
            pOwner = pText;
            const char* pChars = pText->Data();
            tView.pData = tView.nLength ? pChars : nullptr;
            ++pText->nRefs;
        }
        else
        {
            tView.pData = nullptr;
            tView.nLength = 0;
            pOwner = pText;
        }
    }
    Name_140818040(Name_140818040&& t) : tView(t.tView), pOwner(t.pOwner) { t.pOwner = nullptr; }
    ~Name_140818040()
    {
        if (pOwner && pOwner->nRefs-- == 1)
        {
            Text_140818040* pOld = pOwner;
            pOld->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOld, 0);
            else
                sub_00000001407E3030(pOld, 0);
        }
    }
};

static __declspec(noinline) bool sub_00000001407E6080(const String_140818040* pName, const Name_140818040* pKey){ return Same((String_1407E6080*)pName,(StringView_1407E6080*)pKey);}

struct Names_140818040
{
    Name_140818040* pData;                  // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    bool sub_00000001407EFEA0(unsigned int nCapacity);   // 0x00000001407EFEA0

    Index_140818040 Find(const String_140818040& tName) const
    {
        const unsigned int n = nSize;
        const unsigned int nNone = g_0000000141D38140.nValue;
        for (unsigned int i = 0; i < n; ++i)
        {
            if (sub_00000001407E6080(&tName, &pData[i]))
                return i;
        }
        return nNone;
    }

    unsigned int Push(Name_140818040&& tName)
    {
        unsigned int nIndex = nSize;
        unsigned int nNewSize = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return g_0000000141D38140.nValue;
            }
            if (!sub_00000001407EFEA0(nGrow))
                return g_0000000141D38140.nValue;
        }
        Name_140818040* pSlot = &pData[nIndex];
        nSize = nNewSize;
        new (pSlot, Tag_140818040()) Name_140818040(static_cast<Name_140818040&&>(tName));
        return nIndex;
    }
};

struct Table_140818040
{
    void* pUnknown;                         // 0x00
    Names_140818040 tNames;                 // 0x08

    Index_140818040 sub_0000000140818040(const String_140818040& tName);
};

// Gives the index of a name in the table; a name that is not there yet is added at the end.
// 0x0000000140818040
Index_140818040 Table_140818040::sub_0000000140818040(const String_140818040& tName)
{
    Index_140818040 tIndex = tNames.Find(tName);
    if (tIndex.nValue == g_0000000141D38140.nValue)
        tIndex = tNames.Push(Name_140818040(tName));
    return tIndex;
}
