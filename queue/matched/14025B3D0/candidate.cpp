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

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_14025B3D0
{
    ~SharedPtr_14025B3D0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

struct OwnedBuffer_14025B3D0
{
    Buffer tBuffer;

    ~OwnedBuffer_14025B3D0()
    {
        if (tBuffer.nCapacity >= 0)
        {
            void* pMemory = tBuffer.pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_14025B3D0
{
    void* pUnk00;                       // 0x00
    OwnedBuffer_14025B3D0 tBuffer;      // 0x08
    char unk0x20[0xA0];                 // 0x20
    SharedPtr_14025B3D0 tShared;        // 0xC0
};

// Destroys the object's members: drops the shared reference at 0xC0, then frees the owned buffer at 0x08.
// 0x000000014025B3D0
void sub_000000014025B3D0(Object_14025B3D0* pObject)
{
    pObject->~Object_14025B3D0();
}
