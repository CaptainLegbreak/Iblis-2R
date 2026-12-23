struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator141A87F18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_000000014005F410(void* pMemory, unsigned long long nSize);   // 0x000000014005F410
// iblis: differs this caller passes the block and its size (sized delete)
struct Object_1406579A0;
void sub_00000001406579A0(Object_1406579A0* pObject);   // 0x00000001406579A0

extern const char g_000000014173FBA8[];   // 0x000000014173FBA8

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_14067EA80
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Buffer_14067EA80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_14067EA80
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0xF0 - 0x08];
    void* pF0;                              // 0x0F0
    char unk0x0F8[0x118 - 0xF8];
    Buffer_14067EA80 tBuffer118;            // 0x118
    char unk0x130[0x150 - 0x130];
    Buffer_14067EA80 tBuffer150;            // 0x150
    char unk0x168[0x180 - 0x168];
};

// Scalar deleting destructor: frees the buffers at +0x150 and +0x118 and the block at +0xF0, destroys the base,
// then frees (bit 0) through the UI allocator or the sized delete (bit 2).
// 0x000000014067EA80
Object_14067EA80* sub_000000014067EA80(Object_14067EA80* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014173FBA8;
    pThis->tBuffer150.~Buffer_14067EA80();
    pThis->tBuffer118.~Buffer_14067EA80();
    void* pBuffer = pThis->pF0;
    if (pBuffer)
        ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Free(pBuffer);
    sub_00000001406579A0((Object_1406579A0*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Free(pThis);
        }
        else
        {
            sub_000000014005F410(pThis, 0x180);
        }
    }
    return pThis;
}
