struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

inline void FreeIf_140771A40(void* const& rMemory)
{
    void* pMemory = rMemory;
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}

struct Buffer_140771880;
Buffer_140771880* sub_0000000140771880(Buffer_140771880* pBuffer);   // 0x0000000140771880
struct Block_140771900;
Block_140771900* sub_0000000140771900(Block_140771900* pThis);   // 0x0000000140771900

struct Owner_140771A40
{
    Buffer_140771880** ppBuffersBegin;  // 0x00
    Buffer_140771880** ppBuffersEnd;    // 0x08
    Block_140771900** ppBlocksBegin;    // 0x10
    Block_140771900** ppBlocksEnd;      // 0x18
};

// Deletes every buffer and block the object lists, frees both lists and then the object itself.
// 0x0000000140771A40
Owner_140771A40* sub_0000000140771A40(Owner_140771A40* pThis)
{
    for (Buffer_140771880** pp = pThis->ppBuffersBegin, **ppEnd = pThis->ppBuffersEnd; pp != ppEnd;)
    {
        Buffer_140771880* pBuffer = *pp++;
        if (pBuffer)
            sub_0000000140771880(pBuffer);
    }
    FreeIf_140771A40((void* const&)pThis->ppBuffersBegin);
    for (Block_140771900** pp = pThis->ppBlocksBegin, **ppEnd = pThis->ppBlocksEnd; pp != ppEnd;)
    {
        Block_140771900* pBlock = *pp++;
        if (pBlock)
            sub_0000000140771900(pBlock);
    }
    FreeIf_140771A40((void* const&)pThis->ppBlocksBegin);
    GetAllocator()->Free(pThis);
    return pThis;
}
