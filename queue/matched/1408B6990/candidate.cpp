#include <utility>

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

struct RefCount_1408B6AA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// A string whose buffer is freed unless the top bit of the capacity marks it as not owned.
struct String_1408B6AA0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10

    ~String_1408B6AA0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Shared_1408B6AA0
{
    void* pObject;                              // 0x00
    RefCount_1408B6AA0* pRep;                   // 0x08

    ~Shared_1408B6AA0()
    {
        RefCount_1408B6AA0* p = pRep;
        if (p)
        {
            if (_InterlockedExchangeAdd(&p->nUses, -1) == 1)
            {
                p->Destroy();
                long n = _InterlockedExchangeAdd(&p->nWeaks, -1);
                if (n - 1 == 0)
                    p->DeleteThis();
            }
        }
    }
};

// A 0x148-byte record: two owned strings and a shared reference.
struct Record_1408B6AA0
{
    char pad00[0x18];
    String_1408B6AA0 sFirst;                    // 0x18
    char pad30[0xD8 - 0x30];
    Shared_1408B6AA0 tShared;                   // 0xD8
    String_1408B6AA0 sSecond;                   // 0xE8
    char pad100[0x148 - 0x100];

    Record_1408B6AA0(Record_1408B6AA0&& o);   // 0x00000001408B7500
    Record_1408B6AA0& operator=(Record_1408B6AA0&& o);   // 0x00000001408B75E0
};

struct Object_1405A1CA0
{
    ~Object_1405A1CA0();   // 0x00000001405A1CA0
};

struct Owner_1408B6990
{
    char pad00[0x38];
    Record_1408B6AA0* pBegin;                   // 0x38
    Record_1408B6AA0* pEnd;                     // 0x40

    void sub_00000001408B6990(unsigned long long nIndex);
};

// Removes a record by moving the last one into its place.
// 0x00000001408B6990
void Owner_1408B6990::sub_00000001408B6990(unsigned long long nIndex)
{
    Record_1408B6AA0 tLast(std::move(pEnd[-1]));
    pBegin[nIndex] = std::move(tLast);
    reinterpret_cast<Object_1405A1CA0*>(pEnd - 1)->~Object_1405A1CA0();
    --pEnd;
}
