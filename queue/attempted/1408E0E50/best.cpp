#include <intrin.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct StringRep_14050C8D0
{
    volatile long nRefs;                    // 0x00
    char pad04[4];
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aText[1];                          // 0x18
};
struct Name_1408E0E50
{
    StringRep_14050C8D0* pRep;

    Name_1408E0E50(const Name_1408E0E50& t) : pRep(t.pRep) { _InterlockedIncrement(&pRep->nRefs); }
    ~Name_1408E0E50()
    {
        if (_InterlockedDecrement(&pRep->nRefs) <= 0)
            sub_0000000140B3AC60()->Free(pRep);
    }
};
union Value_1408E0E50
{
    bool bValue;
    int nValue;
    int a[4];
};
struct Entry_1408E0E50
{
    Name_1408E0E50 tName;                    // 0x00
    int nId;                                // 0x08
    Value_1408E0E50 tData;                   // 0x0C
};
struct Array_1408E1210;
struct Entry_1408E1210;
Entry_1408E1210* sub_00000001408E1210(Array_1408E1210* pArray, Entry_1408E1210* pEntry);   // 0x00000001408E1210
struct Store_1408E0E50
{
    char pad00[0x38];
    unsigned int nState;                    // 0x38

    bool IsClosed() const { return (nState >> 31) != 0; }
};
int* sub_0000000140E81590(Store_1408E0E50* pStore, int* pId, const char* szName);   // 0x0000000140E81590
bool sub_0000000140E81680(Store_1408E0E50* pStore, int nId, int nKind, const void* pValue);   // 0x0000000140E81680
struct Settings_1408E0E50
{
    char pad00[0x10];
    Store_1408E0E50* pStore;                 // 0x10
    bool bOpen;                             // 0x18
    bool bFixed;                            // 0x19
    char pad1A[0x30 - 0x1A];
    char aWaiting[0x18];                    // 0x30

    bool IsOpen() const { return pStore ? !pStore->IsClosed() : bOpen; }
};

inline bool SetNow_1408E0E50(Store_1408E0E50* pStore, const Name_1408E0E50& tName, const int& nValue)
{
    __declspec(align(8)) int nId;
    return sub_0000000140E81680(pStore, *sub_0000000140E81590(pStore, &nId, tName.pRep->aText), 0x19, &nValue);
}

inline void Push(void* pArray, const Name_1408E0E50& tName, int nId, Value_1408E0E50 tValue)
{
    Entry_1408E0E50 tEntry = { tName, nId, tValue };
    sub_00000001408E1210(reinterpret_cast<Array_1408E1210*>(pArray), reinterpret_cast<Entry_1408E1210*>(&tEntry));
}
inline Value_1408E0E50 Make(int n) { Value_1408E0E50 t; t.nValue = n; return t; }
inline void PushRef(void* pArray, const Name_1408E0E50& tName, int nId, int n) { Push(pArray, tName, nId, Make(n)); }

// Sets the named number in the store, or keeps it for later when there is none yet. True when it was set.
// 0x00000001408E0E50
bool sub_00000001408E0E50(Settings_1408E0E50* pThis, const Name_1408E0E50& tName, int nValue)
{
    Store_1408E0E50* pStore = pThis->pStore;
    __declspec(align(8)) const int tCopy = nValue;
    if (pThis->IsOpen() && pStore)
    {
        if (SetNow_1408E0E50(pStore, tName, tCopy))
            return true;
    }
    if (!pThis->bFixed)
    {
        Value_1408E0E50 tValue; tValue.nValue = nValue; Push(pThis->aWaiting, tName, 6, tValue);
    }
    return false;
}
