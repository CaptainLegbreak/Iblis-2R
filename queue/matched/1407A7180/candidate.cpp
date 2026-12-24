#include <atomic>

typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the default free function takes the memory and flags of the free hook, as 496 matched units declare it

// The block of a counted text: the text lies in place, or behind a pointer when the flags are negative.
struct Text_1407A7180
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
inline void Free(Text_1407A7180* pOld)
{
    pOld->Destroy(0);
    if (g_0000000141CF8068)
        g_0000000141CF8068(pOld, 0);
    else
        sub_0000000140771F10(pOld, 0);
}

struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

struct String_1407A7180;
String_1407A7180* sub_0000000140773860(String_1407A7180* pString, const char* pText, int nLength);   // 0x0000000140773860
// iblis: differs returns the address of the text pointer it fills; the callers read it from rax

// A counted text.
struct String_1407A7180
{
    Text_1407A7180* pText;                  // 0x00

    String_1407A7180() : pText(nullptr) {}
    String_1407A7180(const String_1407A7180& t) : pText(t.pText)
    {
        if (pText)
            ++pText->nRefs;
    }
    ~String_1407A7180()
    {
        if (pText && pText->nRefs-- == 1)
            Free(pText);
    }
    void Set(Text_1407A7180* pNew)
    {
        sub_00000001405AD780(reinterpret_cast<SharedRef_00000001405A5060*>(this), reinterpret_cast<Shared_00000001405A5060*>(pNew));
    }
    String_1407A7180& operator=(String_1407A7180&& t)
    {
        Text_1407A7180* pMine = pText;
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
struct Room_1407A7180
{
    Text_1407A7180* pText;                  // 0x00
    ~Room_1407A7180()
    {
        Text_1407A7180* pOld = pText;
        if (pOld && pOld->nRefs-- == 1)
            Free(pOld);
    }
};

// A piece of text and the block that holds it, if any.
struct Name_1407A7180
{
    const char* pData;                      // 0x00
    unsigned int nLength;                   // 0x08
    String_1407A7180 tOwner;                // 0x10

    String_1407A7180 MakeText() const
    {
        if (!nLength)
            return String_1407A7180();
        Room_1407A7180 tRoom;
        return String_1407A7180(*sub_0000000140773860(reinterpret_cast<String_1407A7180*>(&tRoom), pData, nLength));
    }
    const String_1407A7180& GetText()
    {
        if (tOwner.IsEmpty())
            tOwner = MakeText();
        return tOwner;
    }
};

struct Index_1407A7180
{
    unsigned int nValue;                    // 0x00
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Table_1407A7180
{
    void* pUnknown;                         // 0x00
    Name_1407A7180* pNames;                 // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int nCapacity;                 // 0x14

    bool sub_00000001407A7180(Index_1407A7180 tIndex, String_1407A7180* pText);
};

// Gives the text of a name in the table by index, making the counted text first if the name has none yet; fails for
// an index that is not in the table.
// 0x00000001407A7180
bool Table_1407A7180::sub_00000001407A7180(Index_1407A7180 tIndex, String_1407A7180* pText)
{
    if (tIndex.nValue == (*(Index_1407A7180*)&g_0000000141C48F60).nValue || tIndex.nValue >= nCount)
        return false;
    pText->Set(pNames[tIndex.nValue].GetText().pText);
    return true;
}
