#include <utility>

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

struct RefCount_140845620
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

// A string whose buffer is freed unless the top bit of the capacity marks it as not owned.
struct String_140845620
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10

    ~String_140845620()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Shared_140845620
{
    void* pObject;                              // 0x00
    RefCount_140845620* pRep;                   // 0x08

    ~Shared_140845620()
    {
        RefCount_140845620* p = pRep;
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
struct Record_140845620
{
    char pad00[0x18];
    String_140845620 sFirst;                    // 0x18
    char pad30[0xD8 - 0x30];
    Shared_140845620 tShared;                   // 0xD8
    String_140845620 sSecond;                   // 0xE8
    char pad100[0x148 - 0x100];

    Record_140845620(Record_140845620&& o);   // 0x0000000140846080
    Record_140845620& operator=(Record_140845620&& o);   // 0x0000000140846160
};

struct Owner_140845620
{
    char pad00[0x38];
    Record_140845620* pRecords;                 // 0x38

    void sub_0000000140845620(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two records.
// 0x0000000140845620
void Owner_140845620::sub_0000000140845620(unsigned long long nFirst, unsigned long long nSecond)
{
    std::swap(pRecords[nFirst], pRecords[nSecond]);
}
