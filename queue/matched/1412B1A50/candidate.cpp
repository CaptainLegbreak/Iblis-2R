// Destructor: frees the buffer at +0x10 through the allocator service when it owns its memory, then drops the
// reference held at +0x08 (the counted object deletes itself through slot 3 when the count at +0x0C reaches zero).
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140B3AC60_Service
{
    virtual void Unk00() = 0;
    virtual void Unk08() = 0;
    virtual void Unk10() = 0;
    virtual void Unk18() = 0;
    virtual void Release(void* pHandle) = 0;  // 0x20
};

struct RefCount1412B1A50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();          // 0x18
    long nUses;                         // 0x08
    long nWeaks;                        // 0x0C
};

struct Buffer1412B1A50
{
    void* pData;                        // 0x00
    void* pUnk08;                       // 0x08
    long long nCapacity;                // 0x10
};

struct Object1412B1A50
{
    void* pObject;                      // 0x00
    RefCount1412B1A50* pRef;            // 0x08
    Buffer1412B1A50 tBuffer;            // 0x10
};

// 0x0000000140B3AC60
sub_0000000140B3AC60_Service* sub_0000000140B3AC60();

// 0x00000001412B1A50
void sub_00000001412B1A50(Object1412B1A50* pThis)
{
    if (pThis->tBuffer.nCapacity >= 0)
    {
        void* pData = pThis->tBuffer.pData;
        sub_0000000140B3AC60()->Release(pData);
    }

    RefCount1412B1A50* pRef = pThis->pRef;
    if (pRef)
    {
        if (_InterlockedExchangeAdd(&pRef->nWeaks, -1) == 1)
        {
            pRef->DeleteThis();
        }
    }
}
