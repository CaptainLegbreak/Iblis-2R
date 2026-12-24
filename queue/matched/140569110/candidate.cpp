#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class __declspec(novtable) RefCount_140575050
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
struct Name_140569110
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10
    char aBuffer[0x9B];                         // 0x18

    Name_140569110()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = (long long)0x800000000000009Aull;
        aBuffer[0] = 0;
    }
    ~Name_140569110()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct WeakRef_140569110
{
    void* pObject{nullptr};                      // 0x00
    RefCount_140575050* pRep{nullptr};           // 0x08

    ~WeakRef_140569110()
    {
        RefCount_140575050* const pOld = pRep;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
    }
};
struct alignas(16) Vec4_14057CBD0
{
    float x, y, z, w;
};
#pragma pack(push, 1)
struct Place_140569110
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
struct Rest_140569110 { int n120, n124, n128, n12C; };
struct Record_14057CBD0
{
    Name_140569110 sName;                       // 0x00
    alignas(16) Place_140569110 tPlace;         // 0xC0
    Rest_140569110 tRest;                       // 0x120
    WeakRef_140569110 tOwned;                   // 0x130

    Record_14057CBD0() : sName{}, tPlace{}, tRest{}, tOwned{} {}
    Record_14057CBD0(Record_14057CBD0&& o);     // 0x000000014057CBD0
};

struct Vector_140569110
{
    Record_14057CBD0* pBegin;
    Record_14057CBD0* pEnd;
    Record_14057CBD0* pCapacity;

    Record_14057CBD0* EmplaceReallocate(Record_14057CBD0* pWhere, Record_14057CBD0&& tValue);   // 0x00000001405B5870
};

struct Pool_140594A90;
struct Registry_140594A90
{
    Pool_140594A90& Assure();               // 0x0000000140594A90
};
struct Delegate_140569110
{
    void (*pFn)(void* pInstance, Registry_140594A90* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of records: a paged sparse set of entities with one record per entity, and the delegates told when one
// is added.
struct Pool_140569110;
void sub_00000001405394F0(Pool_140569110* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views
struct Pool_140569110
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_140569110 tValues;           // 0x38
    Delegate_140569110* pBegin;         // 0x50
    Delegate_140569110* pEnd;           // 0x58

    __forceinline Record_14057CBD0* Emplace(Registry_140594A90* pRegistry, unsigned int nEntity)
    {
        {
            Record_14057CBD0 tNew;
            Vector_140569110* v = &tValues;
            if (tValues.pEnd != tValues.pCapacity)
            {
                ::new ((void*)tValues.pEnd) Record_14057CBD0(static_cast<Record_14057CBD0&&>(tNew));
                ++v->pEnd;
            }
            else
                v->EmplaceReallocate(tValues.pEnd, static_cast<Record_14057CBD0&&>(tNew));
        }
        sub_00000001405394F0(this, nEntity);
        Delegate_140569110* pDelegateEnd = pEnd;
        for (Delegate_140569110* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
            pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
        return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
    }
};

// EnTT emplace: finds the pool, adds an empty record for nEntity, tells the delegates and returns the new record.
// 0x0000000140569110
Record_14057CBD0* sub_0000000140569110(Registry_140594A90* pRegistry, unsigned int nEntity)
{
    Pool_140569110& tPool = reinterpret_cast<Pool_140569110&>(pRegistry->Assure());
    return tPool.Emplace(pRegistry, nEntity);
}
