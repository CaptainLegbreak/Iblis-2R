extern "C" int __cdecl atexit(void(__cdecl* pfnFunction)(void));
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void sub_0000000140B8A610();   // 0x0000000140B8A610
void sub_0000000141533BD0();   // 0x0000000141533BD0
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct FileTime_140BFE450;
struct Owner_140BFE450
{
    void Restart(const char* pName);   // 0x0000000140BFE450
    // iblis: differs the time it gets is a place to write to, and the call here sets nothing for it
};

// A text and its length.
struct View_140B8A400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    __forceinline View_140B8A400(const char* p) : pData(p), nSize(*p ? strlen(p) : 0) {}
    __forceinline View_140B8A400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
    __forceinline int Compare(const View_140B8A400& t) const
    {
        const unsigned long long nCommon = t.nSize < nSize ? t.nSize : nSize;
        if (nCommon)
        {
            const int nResult = memcmp(pData, t.pData, nCommon);
            if (nResult != 0)
                return nResult;
        }
        return (int)(nSize - t.nSize);
    }
};
struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aRoom[0x10];                       // 0x18

    __forceinline String_000000014005D040(const String_000000014005D040& t) { sub_000000014005CDB0((String_1400357E0*)this, t.pData, t.nSize); }
    __forceinline ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            void* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// A running event: when it ends, and its name.
struct Item_140BFE450
{
    unsigned long long nEnd;                // 0x00
    String_000000014005D040 tName;          // 0x08
};
struct Vector_140BFE450
{
    Item_140BFE450* pData;                  // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Item_140BFE450* begin() { return pData; }
    __forceinline Item_140BFE450* end() { return pData + nSize; }
};

extern Vector_140BFE450 g_0000000141FCE4C8;   // 0x0000000141FCE4C8
// iblis: differs the same object, seen through the types this unit names
// Empties the list of running events when it is first asked for, and has it cleared at the end.
struct Initializer_140B8A400
{
    Initializer_140B8A400()
    {
        g_0000000141FCE4C8.pData = nullptr;
        g_0000000141FCE4C8.nSize = 0;
        g_0000000141FCE4C8.nCapacity = 0;
        atexit(sub_0000000141533BD0);
    }
};

// Finds the soonest end of the running events of a kind that make the player gain 30 percent more.
// 0x0000000140B8A400
bool sub_0000000140B8A400(int nKind, int* pPercent, unsigned long long* pEnd)
{
    const char* szName;
    switch (nKind)
    {
    case 0:
        szName = "accel-exp-30";
        break;
    case 1:
        szName = "accel-mf-30";
        break;
    case 2:
        szName = "accel-gold-30";
        break;
    default:
        return false;
    }
    static Initializer_140B8A400 s_tInitializer;
    sub_0000000140B8A610();
    ((Owner_140BFE450*)((char*)sub_0000000140B8B7B0() + 0x5085B8))->Restart(szName);
    unsigned long long nSoonest = 0;
    for (Item_140BFE450 tItem : g_0000000141FCE4C8)
    {
        if (View_140B8A400(tItem.tName.pData, tItem.tName.nSize).Compare(szName) == 0 && (nSoonest == 0 || tItem.nEnd < nSoonest))
            nSoonest = tItem.nEnd;
    }
    if (nSoonest == 0)
        return false;
    *pPercent = 30;
    *pEnd = nSoonest;
    return true;
}
