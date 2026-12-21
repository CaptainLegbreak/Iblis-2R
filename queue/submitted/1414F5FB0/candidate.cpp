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

// An owned buffer: the capacity is negative when the storage is not owned.
struct Buffer_1414F5FB0
{
    void* pData;
    long long nSize;
    long long nCapacity;

    ~Buffer_1414F5FB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct RefCount_1414F5FB0
{
    virtual void Slot0();
    virtual void Slot8();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};

// A weak reference: leaving drops the weak count and frees the count block on the last one.
struct WeakRef_1414F5FB0
{
    RefCount_1414F5FB0* pRep;

    ~WeakRef_1414F5FB0()
    {
        RefCount_1414F5FB0* p = pRep;
        if (p && _InterlockedExchangeAdd(&p->nWeaks, -1) == 1)
            p->DeleteThis();
    }
};

struct Member_1414F5FB0
{
    char aData[0x98];

    ~Member_1414F5FB0();   // 0x00000001403231B0
};

struct Handle_1414F5FB0;
void sub_0000000140B85790(void* pHandle);   // 0x0000000140B85790

struct Object_1414F5FB0
{
    char unk0x00[0x10];
    Handle_1414F5FB0* pHandle;              // 0x10
    char unk0x18[0x28 - 0x18];
    WeakRef_1414F5FB0 tOwner;               // 0x28
    Buffer_1414F5FB0 tName;                 // 0x30
    char unk0x48[0x58 - 0x48];
    Member_1414F5FB0 tFirst;                // 0x58
    Member_1414F5FB0 tSecond;               // 0xF0
    char unk0x188[0x2A8 - 0x188];
    Buffer_1414F5FB0 tPath;                 // 0x2A8

    ~Object_1414F5FB0();
};

// Destructor: releases the handle, then the members in reverse order.
// 0x00000001414F5FB0
Object_1414F5FB0::~Object_1414F5FB0()
{
    Handle_1414F5FB0* pCopy = pHandle;
    if (pCopy)
        sub_0000000140B85790(&pCopy);
}
