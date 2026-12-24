#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class __declspec(novtable) RefCount_140506640
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long volatile nUses;                        // 0x08
    long volatile nWeaks;                       // 0x0C
};

// A name with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct Name_1404FA700
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x9B];                         // 0x18

    Name_1404FA700()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = (long long)0x800000000000009Aull;
        aBuffer[0] = 0;
    }
    ~Name_1404FA700()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct WeakRef_1404FA700
{
    void* pObject{nullptr};                      // 0x00
    RefCount_140506640* pRep{nullptr};           // 0x08

    ~WeakRef_1404FA700()
    {
        RefCount_140506640* const pOld = pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
    }
};
struct alignas(16) Vec4_14050E1C0
{
    float x, y, z, w;
};
#pragma pack(push, 1)
struct Place_1404FA700
{
    float aVectors[4][4];                       // 0x00
    bool b100;                                  // 0x40
    char pad101[3];
    float x, y;                                 // 0x44
    int n10C;                                   // 0x4C
    float u, v;                                 // 0x50
    int n118;                                   // 0x58
    bool b11C;                                  // 0x5C
};
#pragma pack(pop)
struct Rest_1404FA700 { int n120, n124, n128, n12C; };
struct Record_14050E1C0
{
    Name_1404FA700 sName;                       // 0x00
    alignas(16) Place_1404FA700 tPlace;         // 0xC0
    Rest_1404FA700 tRest;                       // 0x120
    WeakRef_1404FA700 tOwned;                   // 0x130

    Record_14050E1C0() : sName{}, tPlace{}, tRest{}, tOwned{} {}
    Record_14050E1C0(Record_14050E1C0&& o);     // 0x000000014050E1C0
};

struct Vector_1404FA700
{
    Record_14050E1C0* pBegin;
    Record_14050E1C0* pEnd;
    Record_14050E1C0* pCapacity;

    Record_14050E1C0* EmplaceReallocate(Record_14050E1C0* pWhere, Record_14050E1C0&& tValue);   // 0x0000000140546DA0
};

struct Pool_140526160;
struct Registry_140526160
{
    Pool_140526160& Assure();               // 0x0000000140526160
};
struct Delegate_1404FA700
{
    void (*pFn)(void* pInstance, Registry_140526160* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of records: a paged sparse set of entities with one record per entity, and the delegates told when one
// is added.
struct Pool_1404FA700;
void sub_00000001404CAC50(Pool_1404FA700* pPool, int nEntity);   // 0x00000001404CAC50
// iblis: differs the sparse-set insert other units declared on their own pool views
struct Pool_1404FA700
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_1404FA700 tValues;           // 0x38
    Delegate_1404FA700* pBegin;         // 0x50
    Delegate_1404FA700* pEnd;           // 0x58

    __forceinline Record_14050E1C0* Emplace(Registry_140526160* pRegistry, unsigned int nEntity)
    {
        {
            Record_14050E1C0 tNew;
            Vector_1404FA700* v = &tValues;
            if (tValues.pEnd != tValues.pCapacity)
            {
                ::new ((void*)tValues.pEnd) Record_14050E1C0(static_cast<Record_14050E1C0&&>(tNew));
                ++v->pEnd;
            }
            else
                v->EmplaceReallocate(tValues.pEnd, static_cast<Record_14050E1C0&&>(tNew));
        }
        sub_00000001404CAC50(this, nEntity);
        Delegate_1404FA700* pDelegateEnd = pEnd;
        for (Delegate_1404FA700* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
            pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
        return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    }
};

// EnTT emplace: finds the pool, adds an empty record for nEntity, tells the delegates and returns the new record.
// 0x00000001404FA700
Record_14050E1C0* sub_00000001404FA700(Registry_140526160* pRegistry, unsigned int nEntity)
{
    Pool_1404FA700& tPool = reinterpret_cast<Pool_1404FA700&>(pRegistry->Assure());
    return tPool.Emplace(pRegistry, nEntity);
}
