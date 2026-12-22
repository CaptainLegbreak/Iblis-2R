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

struct RefCount_141392280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0C
};

// A string whose buffer is freed unless the top bit of the capacity marks it as not owned.
struct String_141392280
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10

    ~String_141392280()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Shared_141392280
{
    void* pObject;                              // 0x00
    RefCount_141392280* pRep;                   // 0x08

    ~Shared_141392280()
    {
        RefCount_141392280* p = pRep;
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

struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

struct StringMap_141392280
{
    char aData[0x20];
    ~StringMap_141392280() { sub_0000000140095510(reinterpret_cast<Map_140095510*>(this)); }
};
struct Set_141392280
{
    char aData[0x20];
    ~Set_141392280() { Member_140079D20(reinterpret_cast<D2BucketTable*>(this)); }
};

struct Object_141392280
{
    void* p00;                                  // 0x00
    String_141392280 s08;                       // 0x08
    char pad20[0x10];
    Set_141392280 t30;                          // 0x30
    char pad50[0x08];
    StringMap_141392280 t58;                    // 0x58
    String_141392280 s78;                       // 0x78
    char pad90[0x10];
    String_141392280 sA0;                       // 0xA0
    char padB8[0x18];
    Shared_141392280 tD0;                       // 0xD0
    Shared_141392280 tE0;                       // 0xE0
    Shared_141392280 tF0;                       // 0xF0

    ~Object_141392280();
};

// Destroys the members.
// 0x0000000141392280
Object_141392280::~Object_141392280()
{
}
