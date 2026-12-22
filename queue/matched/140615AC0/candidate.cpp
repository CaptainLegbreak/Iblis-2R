struct IAllocator_140615AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct sub_0000000140BC7BB0_Object;
void sub_0000000140BC7C80(sub_0000000140BC7BB0_Object* pPool);   // 0x0000000140BC7C80
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pList);   // 0x0000000140069240

struct Pool_140615AC0
{
    IAllocator_140615AC0* pAllocator;   // 0x00
    char pad_08[0x78 - 0x08];
    void* pBuffer;                      // 0x78
    int n80;                            // 0x80
    int nCount;                         // 0x84

    __forceinline void Clear()
    {
        sub_0000000140BC7C80(reinterpret_cast<sub_0000000140BC7BB0_Object*>(this));
        if (pBuffer)
        {
            pAllocator->Free(pBuffer);
            pBuffer = nullptr;
        }
        nCount = 0;
    }
};

struct Object_140615AC0
{
    char pad_0[8];
    char list_8[0x30 - 8];              // 0x08
    Pool_140615AC0 tPool;               // 0x30
    char pad_B8[0xC4 - 0xB8];
    int nCount_C4;                      // 0xC4
};

// Resets the object: clears its counters, empties the pool, frees its buffer and clears the list.
// 0x0000000140615AC0
void sub_0000000140615AC0(Object_140615AC0* pThis)
{
    pThis->nCount_C4 = 0;
    pThis->tPool.Clear();
    sub_0000000140069240(reinterpret_cast<Map_140069240*>(pThis->list_8));
}
