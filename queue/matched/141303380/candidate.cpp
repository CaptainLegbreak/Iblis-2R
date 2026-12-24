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

struct RefCount_141303380
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0C
};

// A string whose buffer is freed unless the top bit of the capacity marks it as not owned.
struct String_141303380
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10

    ~String_141303380()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Shared_141303380
{
    void* pObject;                              // 0x00
    RefCount_141303380* pRep;                   // 0x08

    ~Shared_141303380()
    {
        RefCount_141303380* p = pRep;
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

struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

struct StringMap_141303380
{
    char aData[0x20];
    ~StringMap_141303380() { sub_0000000140084B00(reinterpret_cast<Map_140084B00*>(this)); }
};
struct Set_141303380
{
    char aData[0x20];
    ~Set_141303380() { Member_14006EFD0(reinterpret_cast<D2BucketTable*>(this)); }
};

struct Object_141303380
{
    void* p00;                                  // 0x00
    String_141303380 s08;                       // 0x08
    char pad20[0x10];
    Set_141303380 t30;                          // 0x30
    char pad50[0x08];
    StringMap_141303380 t58;                    // 0x58
    String_141303380 s78;                       // 0x78
    char pad90[0x10];
    String_141303380 sA0;                       // 0xA0
    char padB8[0x18];
    Shared_141303380 tD0;                       // 0xD0
    Shared_141303380 tE0;                       // 0xE0
    Shared_141303380 tF0;                       // 0xF0

    ~Object_141303380();
};

// Destroys the members.
// 0x0000000141303380
Object_141303380::~Object_141303380()
{
}
