extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_00000001418129A0;   // 0x00000001418129A0

struct Base_141439490
{
    char aData[0xA8];
    ~Base_141439490();   // 0x0000000141151B90
};

struct String_141439490
{
    void* pData;
    unsigned long long nLength;
    long long nCapacity;

    ~String_141439490()
    {
        if (nCapacity >= 0)
        {
            void* pMem = pData;
            sub_0000000140BB4BD0()->Free(pMem);
        }
    }
};

struct RefCountBase_141439490
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // +0x08
    volatile long nWeaks;   // +0x0C

    void Decwref()
    {
        long nOld = _InterlockedExchangeAdd(&nWeaks, -1);
        if (nOld - 1 == 0)
            DeleteThis();
    }

    void Decref()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            Decwref();
        }
    }
};

struct SharedPtr_141439490
{
    void* pPtr;
    RefCountBase_141439490* pRep;

    ~SharedPtr_141439490()
    {
        if (pRep)
            pRep->Decref();
    }
};

struct Obj_141439490
{
    void* pVtbl;                    // +0x00
    Base_141439490 tBase;           // +0x08
    String_141439490 tStr;          // +0xB0
    char aPadC8[0x10];              // +0xC8
    SharedPtr_141439490 tShared;    // +0xD8

    ~Obj_141439490();
};

// 0x0000000141439490
Obj_141439490::~Obj_141439490()
{
    pVtbl = &g_00000001418129A0;
}
