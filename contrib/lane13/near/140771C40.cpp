struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
extern const char g_00000001416FE470[];   // 0x00000001416FE470
extern const char g_000000014162FB10[];   // 0x000000014162FB10

// A message that owns one raw buffer from the default allocator.
struct Message_1410F7A10
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[8];
    void* pBuffer;                          // 0x18
};

// The scalar deleting destructor: frees the buffer and the metadata member, then the message itself when bit 0 of the
// flags is set.
// 0x0000000140771C40
Message_1410F7A10* sub_0000000140771C40(Message_1410F7A10* pMessage, unsigned int nFlags)
{
    pMessage->pVtbl = g_00000001416FE470;
    void* pBuffer = pMessage->pBuffer;
    IAllocator* pAllocator = GetAllocator();
    if (pBuffer)
        pAllocator->Free(pBuffer);
    sub_0000000140A02FE0(&pMessage->pMetadata);
    pMessage->pVtbl = g_000000014162FB10;
    if (nFlags & 1)
        GetAllocator()->Free(pMessage);
    return pMessage;
}
