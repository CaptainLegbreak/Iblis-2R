struct GlobalAllocator_14091AF30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Buffer_14091AF30
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

struct Element_14091AF30
{
    char pad00[0x30];
    Buffer_14091AF30 tBuffer;               // 0x30
    char padEnd[0x80 - 0x30 - 0x18];
};

// 0x000000014091AF30
void sub_000000014091AF30(Element_14091AF30* pFirst, Element_14091AF30* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Buffer_14091AF30* pBuffer = &pFirst->tBuffer;
        if (pBuffer->nCapacity >= 0)
        {
            if (pBuffer->pData)
                reinterpret_cast<GlobalAllocator_14091AF30*>(&g_0000000141D0CEA0)->Free(pBuffer->pData);
            pBuffer->pData = nullptr;
        }
    }
}
