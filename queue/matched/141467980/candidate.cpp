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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// An owned buffer: the capacity is negative when the storage is not owned.
struct Buffer_141467980
{
    void* pData;
    long long nSize;
    long long nCapacity;

    ~Buffer_141467980()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct RefCount_141467980
{
    virtual void Slot0();
    virtual void Slot8();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

// A weak reference: leaving drops the weak count and frees the count block on the last one.
struct WeakRef_141467980
{
    RefCount_141467980* pRep;

    ~WeakRef_141467980()
    {
        RefCount_141467980* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};

struct Member_141467980
{
    char aData[0x98];

    ~Member_141467980();   // 0x00000001402D9CC0
};

struct Handle_141467980;
void sub_0000000140B0B820(void* pHandle);   // 0x0000000140B0B820

struct Object_141467980
{
    char unk0x00[0x10];
    Handle_141467980* pHandle;              // 0x10
    char unk0x18[0x28 - 0x18];
    WeakRef_141467980 tOwner;               // 0x28
    Buffer_141467980 tName;                 // 0x30
    char unk0x48[0x58 - 0x48];
    Member_141467980 tFirst;                // 0x58
    Member_141467980 tSecond;               // 0xF0
    char unk0x188[0x2A8 - 0x188];
    Buffer_141467980 tPath;                 // 0x2A8

    ~Object_141467980();
};

// Destructor: releases the handle, then the members in reverse order.
// 0x0000000141467980
Object_141467980::~Object_141467980()
{
    Handle_141467980* pCopy = pHandle;
    if (pCopy)
        sub_0000000140B0B820(&pCopy);
}
