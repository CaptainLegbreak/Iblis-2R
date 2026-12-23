#include <atomic>

typedef void (*Free_0000000140614050)(void*, int);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it

// The block of a counted text: the text lies in place, or behind a pointer when the flags are negative.
struct Text_1408182A0
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                 // 0x08
    int nUnknown0C;                         // 0x0C
    int nFlags;                             // 0x10
    int nUnknown14[3];                      // 0x14
    union
    {
        char szLocal[8];                    // 0x20
        const char* pExternal;
    };
    const char* Data() const { return nFlags < 0 ? pExternal : szLocal; }
};

// Ends a text that nobody uses any more.
inline void Free(Text_1408182A0* pOld)
{
    pOld->Destroy(0);
    if (g_0000000141DE7278)
        g_0000000141DE7278(pOld, 0);
    else
        sub_00000001407E3030(pOld, 0);
}

struct Shared_0000000140614050;
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct String_1408182A0;
String_1408182A0* sub_00000001407E4980(String_1408182A0* pString, const char* pText, int nLength);   // 0x00000001407E4980
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// A counted text.
struct String_1408182A0
{
    Text_1408182A0* pText;                  // 0x00

    String_1408182A0() : pText(nullptr) {}
    String_1408182A0(const String_1408182A0& t) : pText(t.pText)
    {
        if (pText)
            ++pText->nRefs;
    }
    ~String_1408182A0()
    {
        if (pText && pText->nRefs-- == 1)
            Free(pText);
    }
    void Set(Text_1408182A0* pNew)
    {
        sub_000000014061D0E0(reinterpret_cast<SharedRef_0000000140614050*>(this), reinterpret_cast<Shared_0000000140614050*>(pNew));
    }
    String_1408182A0& operator=(String_1408182A0&& t)
    {
        Text_1408182A0* pMine = pText;
        pText = t.pText;
        t.pText = pMine;
        t.Set(nullptr);
        return *this;
    }
    bool IsEmpty() const
    {
        const char* pChars = pText ? pText->Data() : nullptr;
        return !pChars || !*pChars;
    }
};
// Room for a text that a call fills in.
struct Room_1408182A0
{
    Text_1408182A0* pText;                  // 0x00
    ~Room_1408182A0()
    {
        Text_1408182A0* pOld = pText;
        if (pOld && pOld->nRefs-- == 1)
            Free(pOld);
    }
};

// A piece of text and the block that holds it, if any.
struct Name_1408182A0
{
    const char* pData;                      // 0x00
    unsigned int nLength;                   // 0x08
    String_1408182A0 tOwner;                // 0x10

    String_1408182A0 MakeText() const
    {
        if (!nLength)
            return String_1408182A0();
        Room_1408182A0 tRoom;
        return String_1408182A0(*sub_00000001407E4980(reinterpret_cast<String_1408182A0*>(&tRoom), pData, nLength));
    }
    const String_1408182A0& GetText()
    {
        if (tOwner.IsEmpty())
            tOwner = MakeText();
        return tOwner;
    }
};

struct Index_1408182A0
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is a one-member class; the compiler reads it again at every compare

struct Table_1408182A0
{
    void* pUnknown;                         // 0x00
    Name_1408182A0* pNames;                 // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int nCapacity;                 // 0x14

    bool sub_00000001408182A0(Index_1408182A0 tIndex, String_1408182A0* pText);
};

// Gives the text of a name in the table by index, making the counted text first if the name has none yet; fails for
// an index that is not in the table.
// 0x00000001408182A0
bool Table_1408182A0::sub_00000001408182A0(Index_1408182A0 tIndex, String_1408182A0* pText)
{
    if (tIndex.nValue == (*(Index_1408182A0*)&g_0000000141D38140).nValue || tIndex.nValue >= nCount)
        return false;
    pText->Set(pNames[tIndex.nValue].GetText().pText);
    return true;
}
