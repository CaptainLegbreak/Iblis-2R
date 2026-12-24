struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void* g_0000000141650520[];   // 0x0000000141650520
extern void* g_00000001416505E8[];   // 0x00000001416505E8

struct Buffer_1405E8060
{
    void* pData;                            // 0x00
    char aUnk08[0x10 - 0x08];
    long long nCapacity;                    // 0x10

    ~Buffer_1405E8060()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_1405E8060
{
    ~Object_1405E8060();   // 0x00000001405F7690
    void** volatile pVtbl;
    char aUnk08[0x98 - 0x08];
    Buffer_1405E8060 tBuffer;               // 0x98
};


// 0x00000001405E8060
void sub_00000001405E8060(Object_1405E8060* pThis)
{
    pThis->pVtbl = g_0000000141650520;
    pThis->tBuffer.~Buffer_1405E8060();
    pThis->pVtbl = g_00000001416505E8;
    pThis->~Object_1405E8060();
}
