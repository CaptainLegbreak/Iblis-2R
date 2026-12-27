struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1407B2BF0;
String_1407B2BF0* sub_00000001407B2BF0();   // 0x00000001407B2BF0
struct Call_140096810
{
    virtual void Destroy(int nFlags);
    virtual int Call(const int& nValue);
};
struct Function_140096810
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;
    };
    void* aStorage[4];

    Call_140096810* Get() { return bHeap ? reinterpret_cast<Call_140096810*>(nValue & ~1ull) : reinterpret_cast<Call_140096810*>(this); }
    int operator()(int n) { return Get()->Call(n); }
};
struct Setting_140096810
{
    char pad00[0x0C];
    int nValue;                             // 0x0C
    char pad10[0x38];
    const char* szName;                     // 0x48
    char pad50[0x78];
    Function_140096810 tChange;                    // 0xC8
    Function_140096810 tCheck;                     // 0xF0
};
struct Settings_140096810
{
    Setting_140096810** ppData;                    // 0x00
    unsigned long long nCount;              // 0x08
};
struct Entry_140096F00
{
    char pad00[0x50];
    const char* szName;                     // 0x50
    char pad58[0x20];
    int nValue;                             // 0x78
};
void sub_140096F00_DestroyRange(Entry_140096F00* pFirst, Entry_140096F00* pLast);   // 0x0000000140096F00
struct Entries_140096810
{
    Entry_140096F00* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Entries_140096810() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    ~Entries_140096810()
    {
        sub_140096F00_DestroyRange(pData, pData + nCount);
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// non-original: noalias stands for what the link knew: the callee keeps no pointer to the list
__declspec(noalias) void sub_0000000140096110(void* pSource, Entries_140096810* pEntries);   // 0x0000000140096110
inline Setting_140096810* Find_140096810(const Entry_140096F00* pEntry)
{
    Settings_140096810* pSettings = reinterpret_cast<Settings_140096810*>(sub_00000001407B2BF0());
    for (Setting_140096810** pp = pSettings->ppData, **ppEnd = pp + pSettings->nCount; pp != ppEnd; ++pp)
    {
        const unsigned char* q = reinterpret_cast<const unsigned char*>(pEntry->szName);
        const int nFirst = *q++;
        int nB = nFirst;
        const unsigned char* p = reinterpret_cast<const unsigned char*>((*pp)->szName);
        int nA = *p++;
        while (nA && nA == nB)
        {
            nA = *p++;
            nB = *q++;
        }
        if (nA == nB)
            return *pp;
    }
    return nullptr;
}
inline void Set_140096810(Setting_140096810* pSetting, int nValue)
{
    Function_140096810& tChange = pSetting->tChange;
    pSetting->nValue = tChange.Get()->Call(pSetting->tCheck.Get()->Call(nValue));
}

// Reads a list of names and numbers and gives each setting of that name its number.
// 0x0000000140096810
void sub_0000000140096810(void* pSource)
{
    Entries_140096810 tEntries;
    sub_0000000140096110(pSource, &tEntries);
    for (Entry_140096F00* p = tEntries.pData, *pEnd = p + tEntries.nCount; p != pEnd; ++p)
    {
        if (Setting_140096810* pSetting = Find_140096810(p))
            Set_140096810(pSetting, p->nValue);
    }
}
