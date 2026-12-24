// 0x00000001412F82B0: resets a session-like object: unregisters two handles, swaps a fresh default record into
// the one at +0x90, notifies, clears the shared-pointer hash map (keeping its buckets), then fires the callback
// at +0x58 if it was armed.
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct Object_1412F84F0;
Object_1412F84F0* sub_00000001412F84F0(Object_1412F84F0* pThis, Object_1412F84F0* pFrom);   // 0x00000001412F84F0

struct String_1412F82B0
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[16];
    String_1412F82B0() { nSize = 0; pData = aBuffer; nCapacity = (long long)0x800000000000000Full; *pData = 0; }
    ~String_1412F82B0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Table_1412F82B0
{
    unsigned long long nBuckets;
    void* pBuckets;
    void* pCount;
    float fMaxLoad;
    Table_1412F82B0() { nBuckets = 8; pCount = nullptr; pBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct FirstTable_1412F82B0 : Table_1412F82B0
{
    ~FirstTable_1412F82B0() { Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this)); }
};
struct SecondTable_1412F82B0 : Table_1412F82B0
{
    ~SecondTable_1412F82B0() { sub_0000000140084B00(reinterpret_cast<Map_140084B00*>(this)); }
};

struct Record_1412F82B0
{
    int nId = 0;
    String_1412F82B0 tName;
    FirstTable_1412F82B0 tFirst;
    unsigned short nFlags = 0;
    SecondTable_1412F82B0 tSecond;
    char pad78[0x08];

};

struct IHandles_1412F82B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(void* pHandle);
    virtual void Slot5();
    virtual void Remove(void* pHandle);
};
struct IOwner_1412F82B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Notify();
};
struct ICallback_1412F82B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Invoke();
};

struct RefCount_1412F82B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;
    long nWeaks;
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};
struct SharedPtr_1412F82B0
{
    void* pObject;
    RefCount_1412F82B0* pRef;
    ~SharedPtr_1412F82B0() { if (pRef) pRef->Release(); }
};
struct Entry_1412F82B0
{
    Entry_1412F82B0* pNext;
    void* pKey;
    SharedPtr_1412F82B0 pValue;
};

struct EntryMap_1412F82B0
{
    unsigned long long nBuckets;
    Entry_1412F82B0** ppBuckets;
    unsigned long long nEntries;
    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                for (Entry_1412F82B0* pEntry = ppBuckets[i]; pEntry; )
                {
                    Entry_1412F82B0* pNext = pEntry->pNext;
                    pEntry->~Entry_1412F82B0();
                    sub_0000000140B3AC60()->Free(pEntry);
                    pEntry = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nEntries = 0;
    }
};
struct Session_1412F82B0
{
    char pad00[0x38];
    IOwner_1412F82B0* pOwner;                      // 0x38
    char pad40[0x08];
    IHandles_1412F82B0* pHandles;               // 0x48
    char pad50[0x08];
    ICallback_1412F82B0 tCallback;              // 0x58
    char pad60[0x30];
    bool bArmed;                                // 0x88
    char pad89[0x07];
    Record_1412F82B0 tRecord;                   // 0x90
    void* pHandleA;                             // 0x110
    void* pHandleB;                             // 0x118
    char pad120[0x08];
    unsigned long long nPending;                // 0x128
    char pad130[0x08];
    EntryMap_1412F82B0 tEntries;                // 0x138
};
static_assert(sizeof(Record_1412F82B0) == 0x80, "record");

// 0x00000001412F82B0
void sub_00000001412F82B0(Session_1412F82B0* pThis)
{
    pThis->pHandles->Release(pThis->pHandleA);
    pThis->pHandles->Remove(pThis->pHandleB);
    bool bArmed = pThis->bArmed;
    pThis->bArmed = false;
    {
        Record_1412F82B0 tEmpty;
        sub_00000001412F84F0(reinterpret_cast<Object_1412F84F0*>(&pThis->tRecord), reinterpret_cast<Object_1412F84F0*>(&tEmpty));
    }
    pThis->pOwner->Notify();
    pThis->nPending = 0;
    pThis->tEntries.Clear();
    if (bArmed)
        pThis->tCallback.Invoke();
}
