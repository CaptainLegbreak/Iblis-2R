// 0x00000001406496C0  destructor body: frees the six owned buffers from 0xB88 down to 0xAC0 (a negative capacity
// marks storage that is not owned), then runs the base destructor

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Buffer_1406496C0
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10
    char aUnk18[0x10];

    __forceinline void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Owner_140186870;
void sub_0000000140186700(Owner_140186870* pObject);   // 0x0000000140186700

struct Object_1406496C0
{
    char aBase[0xAC0];
    Buffer_1406496C0 aBuffers[6];           // 0xAC0
};

// 0x00000001406496C0
void sub_00000001406496C0(Object_1406496C0* pThis)
{
    pThis->aBuffers[5].Release();
    pThis->aBuffers[4].Release();
    pThis->aBuffers[3].Release();
    pThis->aBuffers[2].Release();
    pThis->aBuffers[1].Release();
    pThis->aBuffers[0].Release();
    sub_0000000140186700(reinterpret_cast<Owner_140186870*>(pThis));
}
