#include "D2Assert.h"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern "C" int memcmp(const void* pA, const void* pB, unsigned long long nSize);   // 0x00000001414E2DA0
#pragma intrinsic(memcmp)
extern "C" unsigned long long strlen(const char* p);
#pragma intrinsic(strlen)

// A piece of text.
struct StringView_1402BF7E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1402BF7E0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
    StringView_1402BF7E0(const char* p) : pData(p), nSize(*p ? strlen(p) : 0) {}
};
// A string with its first 15 characters in place; the capacity's top bit says that it doesn't own its storage.
struct String_1402BF7E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    union
    {
        struct
        {
            unsigned long long nCapacity : 63;   // 0x10
            unsigned long long bNotOwned : 1;
        };
        unsigned long long nCapacityWord;
    };
    char aInline[0x10];                     // 0x18

    String_1402BF7E0();
    operator StringView_1402BF7E0() const { return StringView_1402BF7E0(pData, nSize); }
    __forceinline ~String_1402BF7E0()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
String_1402BF7E0 sub_00000001402DC000(const StringView_1402BF7E0& tText, bool* pbInvalid);   // 0x00000001402DC000

struct D2GameStrc
{
    char unk0x00[0x0A];
    char szName[1];                         // 0x0A
};
void* sub_00000001402C3DA0(unsigned long long nKey);   // 0x00000001402C3DA0
struct Slot_14009DE20
{
    void* aEntries[8];                      // 0x00
};
extern Slot_14009DE20 g_0000000141DEC970[0x80];   // 0x0000000141DEC970

inline int Compare(const StringView_1402BF7E0& a, const StringView_1402BF7E0& b)
{
    long long nCommon = b.nSize;
    if (b.nSize >= a.nSize)
        nCommon = a.nSize;
    int n = 0;
    if (nCommon != 0)
        n = memcmp(a.pData, b.pData, nCommon);
    if (n != 0)
        return n;
    return (int)a.nSize - (int)b.nSize;
}

inline int CompareNames(const char* szName, const String_1402BF7E0& tName, bool& bInvalid)
{
    const String_1402BF7E0 tOther = sub_00000001402DC000(StringView_1402BF7E0(szName), &bInvalid);
    D2_ASSERT(!bInvalid);
    return Compare(tOther, tName);
}
inline bool IsTaken(unsigned long long hGame, const String_1402BF7E0& tName, bool& bInvalid)
{
    if (hGame + 1 <= 1)
        return false;
    D2GameStrc* pGame = static_cast<D2GameStrc*>(sub_00000001402C3DA0(hGame));
    D2_ASSERT(pGame);
    return CompareNames(pGame->szName, tName, bInvalid) == 0;
}
template<class T, class F> inline bool AnyOf(T pFirst, T pLast, F fnTest)
{
    for (; pFirst != pLast; ++pFirst)
        if (fnTest(*pFirst))
            return true;
    return false;
}
// Says whether no game has a name yet, whatever the case of its letters; 0 as well when the name is not good.
// 0x00000001402BF7E0
int sub_00000001402BF7E0(const char* szName)
{
    bool bInvalid = false;
    const String_1402BF7E0 tName = sub_00000001402DC000(StringView_1402BF7E0(szName), &bInvalid);
    int bFree = 0;
    if (!bInvalid && !AnyOf(&g_0000000141DEC970[0].aEntries[0], &g_0000000141DEC970[0].aEntries[0] + 1024, [&](void* h) { return IsTaken(reinterpret_cast<unsigned long long>(h), tName, bInvalid); }))
        bFree = 1;
    return bFree;
}
