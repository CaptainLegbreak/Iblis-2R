struct GlobalAllocator_1408F5B10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Buffer_1408F5B10
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

struct Element_1408F5B10
{
    char pad00[0x10];
    Buffer_1408F5B10 tBuffer;               // 0x10
    char padEnd[0x50 - 0x10 - 0x18];
};

// 0x00000001408F5B10
void sub_00000001408F5B10(Element_1408F5B10* pFirst, Element_1408F5B10* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Buffer_1408F5B10* pBuffer = &pFirst->tBuffer;
        if (pBuffer->nCapacity >= 0)
        {
            if (pBuffer->pData)
                reinterpret_cast<GlobalAllocator_1408F5B10*>(&g_0000000141D0CEA0)->Free(pBuffer->pData);
            pBuffer->pData = nullptr;
        }
    }
}
