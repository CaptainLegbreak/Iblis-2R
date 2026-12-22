// 0x0000000141386F30: resets a session-like object: unregisters two handles, swaps a fresh default record into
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
struct Object_141387170;
Object_141387170* sub_0000000141387170(Object_141387170* pThis, Object_141387170* pFrom);   // 0x0000000141387170

struct String_141386F30
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;
    char aBuffer[16];
    String_141386F30() { nSize = 0; pData = aBuffer; nCapacity = (long long)0x800000000000000Full; *pData = 0; }
    ~String_141386F30()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Table_141386F30
{
    unsigned long long nBuckets;
    void* pBuckets;
    void* pCount;
    float fMaxLoad;
    Table_141386F30() { nBuckets = 8; pCount = nullptr; pBuckets = nullptr; fMaxLoad = 1.0f; }
};
struct FirstTable_141386F30 : Table_141386F30
{
    ~FirstTable_141386F30() { Member_140079D20(reinterpret_cast<D2BucketTable*>(this)); }
};
struct SecondTable_141386F30 : Table_141386F30
{
    ~SecondTable_141386F30() { sub_0000000140095510(reinterpret_cast<Map_140095510*>(this)); }
};

struct Record_141386F30
{
    int nId = 0;
    String_141386F30 tName;
    FirstTable_141386F30 tFirst;
    unsigned short nFlags = 0;
    SecondTable_141386F30 tSecond;
    char pad78[0x08];

};

struct IHandles_141386F30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Release(void* pHandle);
    virtual void Slot5();
    virtual void Remove(void* pHandle);
};
struct IOwner_141386F30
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
struct ICallback_141386F30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Invoke();
};

struct RefCount_141386F30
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
struct SharedPtr_141386F30
{
    void* pObject;
    RefCount_141386F30* pRef;
    ~SharedPtr_141386F30() { if (pRef) pRef->Release(); }
};
struct Entry_141386F30
{
    Entry_141386F30* pNext;
    void* pKey;
    SharedPtr_141386F30 pValue;
};

struct EntryMap_141386F30
{
    unsigned long long nBuckets;
    Entry_141386F30** ppBuckets;
    unsigned long long nEntries;
    void Clear()
    {
        if (ppBuckets)
        {
            for (unsigned long long i = 0; i < nBuckets; ++i)
            {
                for (Entry_141386F30* pEntry = ppBuckets[i]; pEntry; )
                {
                    Entry_141386F30* pNext = pEntry->pNext;
                    pEntry->~Entry_141386F30();
                    sub_0000000140BB4BD0()->Free(pEntry);
                    pEntry = pNext;
                }
                ppBuckets[i] = nullptr;
            }
        }
        nEntries = 0;
    }
};
struct Session_141386F30
{
    char pad00[0x38];
    IOwner_141386F30* pOwner;                      // 0x38
    char pad40[0x08];
    IHandles_141386F30* pHandles;               // 0x48
    char pad50[0x08];
    ICallback_141386F30 tCallback;              // 0x58
    char pad60[0x28];
    bool bArmed;                                // 0x88
    char pad89[0x07];
    Record_141386F30 tRecord;                   // 0x90
    void* pHandleA;                             // 0x110
    void* pHandleB;                             // 0x118
    char pad120[0x08];
    unsigned long long nPending;                // 0x128
    char pad130[0x08];
    EntryMap_141386F30 tEntries;                // 0x138
};
static_assert(sizeof(Record_141386F30) == 0x80, "record");

// 0x0000000141386F30
void sub_0000000141386F30(Session_141386F30* pThis)
{
    pThis->pHandles->Release(pThis->pHandleA);
    pThis->pHandles->Remove(pThis->pHandleB);
    bool bArmed = pThis->bArmed;
    pThis->bArmed = false;
    {
        Record_141386F30 tEmpty;
        sub_0000000141387170(reinterpret_cast<Object_141387170*>(&pThis->tRecord), reinterpret_cast<Object_141387170*>(&tEmpty));
    }
    pThis->pOwner->Notify();
    pThis->nPending = 0;
    pThis->tEntries.Clear();
    if (bArmed)
        pThis->tCallback.Invoke();
}
