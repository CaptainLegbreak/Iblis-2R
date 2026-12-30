// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60


struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};


extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct IRefCount
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;                        // 0x08
    volatile long nWeaks;                       // 0x0c

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            volatile long* const pn = &nWeaks;
            long nLeft = _InterlockedExchangeAdd(pn, -1);
            if (nLeft - 1 == 0)
                DeleteThis();
        }
    }
};
struct Shared_141471AD0
{
    void* pObject;                              // 0x00
    IRefCount* pRep;                            // 0x08

    __forceinline ~Shared_141471AD0()
    {
        IRefCount* const p = pRep;
        if (p)
            p->Release();
    }
};
// The top bit of the capacity read as a sign.
struct Text_141471AD0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10, negative: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline ~Text_141471AD0()
    {
        if (nCapacity >= 0)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
};
struct Tree_0000000141472430;
void sub_0000000141472430(Tree_0000000141472430* pTree);   // 0x0000000141472430
struct Rules_141472430
{
    void* pRoot;                                // 0x00

    __forceinline ~Rules_141472430() { sub_0000000141472430(reinterpret_cast<Tree_0000000141472430*>(this)); }
};
struct FlowControl_141471AD0
{
    void* p00;                                  // 0x00
    Shared_141471AD0 t08;                       // 0x08
    int n18;                                    // 0x18
    Shared_141471AD0 t20;                       // 0x20
    Shared_141471AD0 t30;                       // 0x30
    Shared_141471AD0 t40;                       // 0x40
    Shared_141471AD0 t50;                       // 0x50
    Shared_141471AD0 t60;                       // 0x60
    Shared_141471AD0 t70;                       // 0x70
    Text_141471AD0 t80;                         // 0x80
    Text_141471AD0 tEtag;                       // 0xa8
    char aD0[8];                                // 0xd0
    Rules_141472430 tRules;                     // 0xd8

    ~FlowControl_141471AD0();
};

// 0x0000000141471AD0
FlowControl_141471AD0::~FlowControl_141471AD0()
{
}
