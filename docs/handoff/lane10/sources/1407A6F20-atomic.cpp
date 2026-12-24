#include <atomic>
struct Tag_1407A6F20 {};
inline void* operator new(unsigned long long, void* pPlace, Tag_1407A6F20) noexcept { return pPlace; }
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct StringData_140774F60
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

struct String_140774F60
{
    StringData_140774F60* pData;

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

struct StringView_140774F60
{
    const char* pText;          // 0x00
    unsigned int nLength;       // 0x08
};

static __forceinline bool Same(String_140774F60* pString, const StringView_140774F60* pView)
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

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it

// The block of a counted text: flags with the length, then the text in place, or a pointer to it when the top flag is set.
struct Text_1407A6F20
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

struct String_1407A6F20
{
    Text_1407A6F20* pText;                  // 0x00
};

struct Index_1407A6F20
{
    unsigned int nValue;                    // 0x00
    Index_1407A6F20() {}
    Index_1407A6F20(unsigned int n) : nValue(n) {}
};
struct Invalid_1407A6F20
{
    unsigned int nValue;                    // 0x00
};
extern Invalid_1407A6F20 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is a one-member class; the compiler reads it again at every compare

struct View_1407A6F20
{
    const char* pData;                      // 0x00
    unsigned int nLength;                   // 0x08
};

// A piece of text and the block that holds it.
struct Name_1407A6F20
{
    View_1407A6F20 tView;                   // 0x00
    Text_1407A6F20* pOwner;                 // 0x10

    Name_1407A6F20(const String_1407A6F20& tText)
    {
        Text_1407A6F20* pText = tText.pText;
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
    Name_1407A6F20(Name_1407A6F20&& t) : tView(t.tView), pOwner(t.pOwner) { t.pOwner = nullptr; }
    ~Name_1407A6F20()
    {
        if (pOwner && pOwner->nRefs-- == 1)
        {
            Text_1407A6F20* pOld = pOwner;
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
};

static __declspec(noinline) bool sub_0000000140774F60(const String_1407A6F20* pName, const Name_1407A6F20* pKey){ return Same((String_140774F60*)pName,(StringView_140774F60*)pKey);}

struct Names_1407A6F20
{
    Name_1407A6F20* pData;                  // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C

    bool sub_000000014077ED80(unsigned int nCapacity);   // 0x000000014077ED80

    Index_1407A6F20 Find(const String_1407A6F20& tName) const
    {
        const unsigned int n = nSize;
        const unsigned int nNone = g_0000000141C48F60.nValue;
        for (unsigned int i = 0; i < n; ++i)
        {
            if (sub_0000000140774F60(&tName, &pData[i]))
                return i;
        }
        return nNone;
    }

    unsigned int Push(Name_1407A6F20&& tName)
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
                    return g_0000000141C48F60.nValue;
            }
            if (!sub_000000014077ED80(nGrow))
                return g_0000000141C48F60.nValue;
        }
        Name_1407A6F20* pSlot = &pData[nIndex];
        nSize = nNewSize;
        new (pSlot, Tag_1407A6F20()) Name_1407A6F20(static_cast<Name_1407A6F20&&>(tName));
        return nIndex;
    }
};

struct Table_1407A6F20
{
    void* pUnknown;                         // 0x00
    Names_1407A6F20 tNames;                 // 0x08

    Index_1407A6F20 sub_00000001407A6F20(const String_1407A6F20& tName);
};

// Gives the index of a name in the table; a name that is not there yet is added at the end.
// 0x00000001407A6F20
Index_1407A6F20 Table_1407A6F20::sub_00000001407A6F20(const String_1407A6F20& tName)
{
    Index_1407A6F20 tIndex = tNames.Find(tName);
    if (tIndex.nValue == g_0000000141C48F60.nValue)
        tIndex = tNames.Push(Name_1407A6F20(tName));
    return tIndex;
}
