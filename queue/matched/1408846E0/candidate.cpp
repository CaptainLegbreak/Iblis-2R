struct GlobalAllocator_1408846E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Buffer_1408846E0
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

struct Element_1408846E0
{
    char pad00[0x10];
    Buffer_1408846E0 tBuffer;               // 0x10
    char padEnd[0x50 - 0x10 - 0x18];
};

// 0x00000001408846E0
void sub_00000001408846E0(Element_1408846E0* pFirst, Element_1408846E0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Buffer_1408846E0* pBuffer = &pFirst->tBuffer;
        if (pBuffer->nCapacity >= 0)
        {
            if (pBuffer->pData)
                reinterpret_cast<GlobalAllocator_1408846E0*>(&g_0000000141C1DCD0)->Free(pBuffer->pData);
            pBuffer->pData = nullptr;
        }
    }
}
