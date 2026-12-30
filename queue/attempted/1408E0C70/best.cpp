// iblis: std:c++17
#include <intrin.h>
#include <string.h>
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
struct Name_1408E0C70
{
    StringRep_14050C8D0* pRep;

    Name_1408E0C70(const Name_1408E0C70& t) : pRep(t.pRep) { _InterlockedIncrement(&pRep->nRefs); }
    ~Name_1408E0C70()
    {
        if (_InterlockedDecrement(&pRep->nRefs) <= 0)
            sub_0000000140B3AC60()->Free(pRep);
    }
};
struct F2 { float x, y; }; struct F3 { float x, y, z; }; struct F4 { float x, y, z, w; };
union Value_1408E0C70
{
    float f;
    F2 t2;
    F3 t3;
    F4 t4;
};
#pragma pack(push, 4)
struct Entry_1408E0C70
{
    Name_1408E0C70 tName;                    // 0x00
    int nId;                                // 0x08
    Value_1408E0C70 tData;                   // 0x0C

    Entry_1408E0C70(const Name_1408E0C70& t, int n, const Value_1408E0C70 tValue) : tName(t), nId(n), tData(tValue) {}
};
#pragma pack(pop)
struct Array_1408E1210;
struct Entry_1408E1210;
Entry_1408E1210* sub_00000001408E1210(Array_1408E1210* pArray, Entry_1408E1210* pEntry);   // 0x00000001408E1210
struct Store_1408E0C70
{
    char pad00[0x38];
    unsigned int nState;                    // 0x38

    bool IsClosed() const { return (nState >> 31) != 0; }
};
int* sub_0000000140E81590(Store_1408E0C70* pStore, int* pId, const char* szName);   // 0x0000000140E81590
bool sub_0000000140E81680(Store_1408E0C70* pStore, int nId, int nKind, const void* pValue, bool bForce);   // 0x0000000140E81680
struct Settings_1408E0C70
{
    char pad00[0x10];
    Store_1408E0C70* pStore;                 // 0x10
    bool bOpen;                             // 0x18
    bool bFixed;                            // 0x19
    char pad1A[0x30 - 0x1A];
    char aWaiting[0x18];                    // 0x30

    bool IsOpen() const { if (pStore)
            return pStore->IsClosed() ^ 1;
        return bOpen; }
};

template <class T> inline bool SetNow(const Settings_1408E0C70* p, const Name_1408E0C70& tName, T passed)
{
    if (p->IsOpen() && p->pStore)
    {
        Store_1408E0C70* pStore = p->pStore;
        int nId;
        return sub_0000000140E81680(pStore, *sub_0000000140E81590(pStore, &nId, tName.pRep->aText), 0x1F, &passed, false);
    }
    return false;
}
inline bool Busy() { return false; }
inline void AddKind(void* pWaiting, const Name_1408E0C70& tName, const Value_1408E0C70& v) { Entry_1408E0C70 t(tName, 1, v); sub_00000001408E1210(reinterpret_cast<Array_1408E1210*>(pWaiting), (Entry_1408E1210*)(&t)); }
inline void AddFloat(void* pWaiting, const Name_1408E0C70& tName, float f) { Value_1408E0C70 v; v.f = f; AddKind(pWaiting, tName, v); }
inline void Add(void* pWaiting, const Entry_1408E0C70& t) { sub_00000001408E1210(reinterpret_cast<Array_1408E1210*>(pWaiting), (Entry_1408E1210*)(&t)); }
inline Value_1408E0C70 Make(float f) { Value_1408E0C70 t; t.f = f; return t; }

// Sets the named number in the store, or keeps it for later when there is none yet. True when it was set.
// 0x00000001408E0C70
bool sub_00000001408E0C70(Settings_1408E0C70* pThis, const Name_1408E0C70& tName, float fValue)
{
    if (SetNow(pThis, tName, fValue))
        return true;
    if (!pThis->bFixed && !Busy())
    {
        AddFloat(pThis->aWaiting, tName, fValue);
    }
    return false;
}
