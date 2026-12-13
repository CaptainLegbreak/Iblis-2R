struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_000000014173D550[];   // 0x000000014173D550
extern void* g_000000014173D618[];   // 0x000000014173D618

struct Buffer_1406579A0
{
    void* pData;                            // 0x00
    char aUnk08[0x10 - 0x08];
    long long nCapacity;                    // 0x10

    ~Buffer_1406579A0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1406579A0
{
    void** volatile pVtbl;
    char aUnk08[0x98 - 0x08];
    Buffer_1406579A0 tBuffer;               // 0x98
};

void sub_0000000140666FD0(Object_1406579A0* pThis);   // 0x0000000140666FD0

// 0x00000001406579A0
void sub_00000001406579A0(Object_1406579A0* pThis)
{
    pThis->pVtbl = g_000000014173D550;
    pThis->tBuffer.~Buffer_1406579A0();
    pThis->pVtbl = g_000000014173D618;
    sub_0000000140666FD0(pThis);
}
