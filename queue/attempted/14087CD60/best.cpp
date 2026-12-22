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

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = (long long)0x800000000000003Full;
        aBuffer[0] = 0;
    }
    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    ~Inner_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Vector_14087CD60
{
    Inner_14051EDB0* pBegin;
    Inner_14051EDB0* pEnd;
    Inner_14051EDB0* pCapacity;

    Inner_14051EDB0* EmplaceReallocate(Inner_14051EDB0* pWhere, Inner_14051EDB0&& tValue);   // 0x00000001408BF550

    Inner_14051EDB0& EmplaceBack(Inner_14051EDB0&& tValue)
    {
        Inner_14051EDB0* pWhere = pEnd;
        if (pWhere != pCapacity)
        {
            new (pWhere) Inner_14051EDB0(static_cast<Inner_14051EDB0&&>(tValue));
            ++pEnd;
            return *pWhere;
        }
        return *EmplaceReallocate(pWhere, static_cast<Inner_14051EDB0&&>(tValue));
    }
};

struct Registry_14087CD60;
struct Delegate_14087CD60
{
    void (*pFn)(void* pInstance, Registry_14087CD60* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                                                                   // 0x08
};

// EnTT storage of strings: a paged sparse set of entities with one string per entity, and the delegates told when one
// is added.
struct Pool_14087CD60
{
    char _unk0x00[0x8];
    unsigned int** ppPages;             // 0x08
    char _unk0x10[0x28];
    Vector_14087CD60 tValues;           // 0x38
    Delegate_14087CD60* pBegin;         // 0x50
    Delegate_14087CD60* pEnd;           // 0x58

    Inner_14051EDB0* Emplace(Registry_14087CD60* pRegistry, unsigned int nEntity);
};

void sub_00000001405394F0(Pool_14087CD60* pPool, int nEntity);   // 0x00000001405394F0
// iblis: differs the sparse-set insert other units declared on their own pool views

// EnTT emplace: adds an empty string for nEntity, tells the delegates and returns the new string.
// 0x000000014087CD60
Inner_14051EDB0* Pool_14087CD60::Emplace(Registry_14087CD60* pRegistry, unsigned int nEntity)
{
    tValues.EmplaceBack(Inner_14051EDB0());
    sub_00000001405394F0(this, nEntity);
    Delegate_14087CD60* pDelegateEnd = pEnd;
    for (Delegate_14087CD60* pDelegate = pBegin; pDelegate != pDelegateEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
    return &tValues.pBegin[ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF]];
}
