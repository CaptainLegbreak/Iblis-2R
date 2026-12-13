struct GlobalAllocator_14090DF20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

struct Buffer_14090DF20
{
    void* pData;                            // 0x00
    long long nCount;                       // 0x08
    long long nCapacity;                    // 0x10   negative: storage not owned
};

struct Element_14090DF20
{
    char pad00[0x8];
    Buffer_14090DF20 tBuffer;               // 0x8
    char padEnd[0x40 - 0x8 - 0x18];
};

// 0x000000014090DF20
void sub_000000014090DF20(Element_14090DF20* pFirst, Element_14090DF20* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        Buffer_14090DF20* pBuffer = &pFirst->tBuffer;
        if (pBuffer->nCapacity >= 0)
        {
            if (pBuffer->pData)
                reinterpret_cast<GlobalAllocator_14090DF20*>(&g_0000000141D0CEA0)->Free(pBuffer->pData);
            pBuffer->pData = nullptr;
        }
    }
}
