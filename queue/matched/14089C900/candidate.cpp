struct GlobalAllocator_14089C900
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

struct Buffer_14089C900
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

struct Element_14089C900
{
    char pad00[0x8];
    Buffer_14089C900 tBuffer;               // 0x8
    char padEnd[0x40 - 0x8 - 0x18];
};

// 0x000000014089C900
void sub_000000014089C900(Element_14089C900* pFirst, Element_14089C900* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Buffer_14089C900* pBuffer = &pFirst->tBuffer;
        if (pBuffer->nCapacity >= 0)
        {
            if (pBuffer->pData)
                reinterpret_cast<GlobalAllocator_14089C900*>(&g_0000000141C1DCD0)->Free(pBuffer->pData);
            pBuffer->pData = nullptr;
        }
    }
}
