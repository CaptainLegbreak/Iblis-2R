struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140085E30(void* pObject);   // 0x0000000140085E30
// iblis: differs only the object in rcx is passed here; the other unit gives it four parameters

struct Buffer_1400863A0
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: buffer not owned
};

// Inlined buffer destructor: frees the buffer when owned and clears the pointer.
inline void FreeBuffer_1400863A0(Buffer_1400863A0* pBuffer)
{
    if (!(pBuffer->nCapacity & 0x8000000000000000ull))
    {
        void* pMemory = pBuffer->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pBuffer->pData = nullptr;
    }
}

struct Object_1400863A0
{
    char unk0x00[0x30];
    Buffer_1400863A0 buffer30;              // 0x30
    char unk0x48[0x58 - 0x48];
    Buffer_1400863A0 buffer58;              // 0x58
    char unk0x70[0x78 - 0x70];
    char member78[1];                       // 0x78, destroyed by 0x140085E30
};

// Destructor body: the member at +0x78, then the buffers at +0x58 and +0x30 (reverse declaration order).
// 0x00000001400863A0
void sub_00000001400863A0(Object_1400863A0* pThis)
{
    sub_0000000140085E30(pThis->member78);
    FreeBuffer_1400863A0(&pThis->buffer58);
    FreeBuffer_1400863A0(&pThis->buffer30);
}
