#include <string.h>

struct Entry_140078610
{
    char aData[0xD0];
};
#pragma pack(push, 4)
struct Pair_1402EE5F0
{
    long long nBoth;                        // 0x00

    __forceinline Pair_1402EE5F0(long long n) : nBoth(n) {}
};
#pragma pack(pop)
// An array with room for its first entries inside; its capacity is below 0 while it uses them.
struct FirstList_1402EE5F0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x28];                     // 0x18

    __forceinline FirstList_1402EE5F0() : pData(aInline), nCapacity(-9223372036854775807LL + 2) { nCount = 0; }
};
struct SecondList_1402EE5F0
{
    Entry_140078610* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
    char aInline[8 * sizeof(Entry_140078610)];  // 0x18

    __forceinline SecondList_1402EE5F0() : pData(reinterpret_cast<Entry_140078610*>(aInline)), nCapacity(-9223372036854775807LL + 7) { nCount = 0; }
};
struct Value
{
    int a;                                  // 0x000
    Pair_1402EE5F0 b;                       // 0x004
    Pair_1402EE5F0 d;                       // 0x00C
    Pair_1402EE5F0 f;                       // 0x014
    FirstList_1402EE5F0 first;              // 0x020
    SecondList_1402EE5F0 second;            // 0x060
    int tail;                               // 0x6F8

    __forceinline Value() : a(1), b(1), d(1), f(0), tail(0) {}
    ~Value();   // 0x0000000140078550
    Value& operator=(const Value& other);   // 0x00000001402EB3E0
};
struct State_1402EE5F0
{
    bool bListed;                           // 0x00
    int nId;                                // 0x04
    Value tValue;                           // 0x08

    __forceinline State_1402EE5F0() : bListed(false), nId(-1) {}
};
struct Level_1402EE5F0
{
    char aUnknown000[0x2E8];
    State_1402EE5F0 tState;                 // 0x2E8
};
struct SmallRow_1402EEBF0
{
    int nKey;                               // 0x00
    int nUnknown04;                         // 0x04
    int nUnknown08;                         // 0x08
    unsigned char bCancelled;               // 0x0C
};
struct SmallRows_1402EEBF0
{
    SmallRow_1402EEBF0* pData;              // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10

    SmallRow_1402EEBF0* begin() { return pData; }
    SmallRow_1402EEBF0* end() { return pData + nCount; }
    __forceinline void erase(SmallRow_1402EEBF0* pFirst, SmallRow_1402EEBF0* pLast)
    {
        if (pFirst == pLast)
            return;
        const unsigned long long nTail = end() - pLast;
        memcpy(pFirst, pLast, nTail * sizeof(SmallRow_1402EEBF0));
        nCount = (pFirst + nTail) - pData;
    }
};
// The object whose watches the callee drops.
struct Owner
{
    char aUnknown0000[0x1D0];
    Level_1402EE5F0* apLevels[1];           // 0x01D0
    char aUnknown01D8[0x5820 - 0x1D8];
    SmallRows_1402EEBF0 tSmall;             // 0x5820

    bool Remove(int nLevel);                // 0x00000001402EE5F0
};

template <class T, class F> __forceinline T* RemoveIf(T* pFirst, T* pLast, F fMatch)
{
    while (pFirst != pLast)
    {
        T* pNext = pFirst + 1;
        if (fMatch(*pFirst))
        {
            for (; pNext != pLast; ++pNext)
            {
                if (!fMatch(*pNext))
                    *pFirst++ = *pNext;
            }
            return pFirst;
        }
        pFirst = pNext;
    }
    return pFirst;
}

// Puts a level's special state back to its start and drops its row.
// 0x00000001402EE5F0
bool Owner::Remove(int nLevel)
{
    if (tSmall.nCount <= 0)
        return false;
    Level_1402EE5F0* pLevel = apLevels[nLevel];
    if (!pLevel)
        return false;
    pLevel->tState = State_1402EE5F0();
    tSmall.erase(RemoveIf(tSmall.begin(), tSmall.end(), [nLevel](const SmallRow_1402EEBF0& tRow) { return tRow.nKey == nLevel; }), tSmall.end());
    return true;
}
