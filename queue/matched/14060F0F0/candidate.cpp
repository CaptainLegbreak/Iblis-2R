struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IAllocator141998D18 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
void sub_0000000140063C80(void* pMemory, unsigned long long nSize);   // 0x0000000140063C80
// iblis: differs this caller passes the block and its size (sized delete)
struct Object_1405E8060;
void sub_00000001405E8060(Object_1405E8060* pObject);   // 0x00000001405E8060

extern const char g_0000000141652F20[];   // 0x0000000141652F20

// A buffer freed through the engine allocator unless the capacity is negative (borrowed storage).
struct Buffer_14060F0F0
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    __forceinline ~Buffer_14060F0F0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_14060F0F0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0xF0 - 0x08];
    void* pF0;                              // 0x0F0
    char unk0x0F8[0x118 - 0xF8];
    Buffer_14060F0F0 tBuffer118;            // 0x118
    char unk0x130[0x150 - 0x130];
    Buffer_14060F0F0 tBuffer150;            // 0x150
    char unk0x168[0x180 - 0x168];
};

// Scalar deleting destructor: frees the buffers at +0x150 and +0x118 and the block at +0xF0, destroys the base,
// then frees (bit 0) through the UI allocator or the sized delete (bit 2).
// 0x000000014060F0F0
Object_14060F0F0* sub_000000014060F0F0(Object_14060F0F0* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141652F20;
    pThis->tBuffer150.~Buffer_14060F0F0();
    pThis->tBuffer118.~Buffer_14060F0F0();
    void* pBuffer = pThis->pF0;
    if (pBuffer)
        ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pBuffer);
    sub_00000001405E8060((Object_1405E8060*)pThis);
    if (nFlags & 1)
    {
        if (!(nFlags & 4))
        {
            ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Free(pThis);
        }
        else
        {
            sub_0000000140063C80(pThis, 0x180);
        }
    }
    return pThis;
}
