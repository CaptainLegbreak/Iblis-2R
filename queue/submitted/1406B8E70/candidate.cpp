// 0x00000001406B8E70  destructor body: frees the six owned buffers from 0xB88 down to 0xAC0 (a negative capacity
// marks storage that is not owned), then runs the base destructor

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_1406B8E70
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
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Owner_1401C8C90;
void sub_00000001401C8B20(Owner_1401C8C90* pObject);   // 0x00000001401C8B20

struct Object_1406B8E70
{
    char aBase[0xAC0];
    Buffer_1406B8E70 aBuffers[6];           // 0xAC0
};

// 0x00000001406B8E70
void sub_00000001406B8E70(Object_1406B8E70* pThis)
{
    pThis->aBuffers[5].Release();
    pThis->aBuffers[4].Release();
    pThis->aBuffers[3].Release();
    pThis->aBuffers[2].Release();
    pThis->aBuffers[1].Release();
    pThis->aBuffers[0].Release();
    sub_00000001401C8B20(reinterpret_cast<Owner_1401C8C90*>(pThis));
}
