// Ported by tools/clone_port.py from the verified 0x000000014117BF30 (sub_000000014117BF30): the same code once relocations are masked.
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
extern const char g_00000001417EB940[];   // 0x00000001417EB940
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// A message that owns one raw buffer from the default allocator.
struct Message_14117BF30
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    char pad10[8];
    void* pBuffer;                          // 0x18
};

// The scalar deleting destructor: frees the buffer and the metadata member, then the message itself when bit 0 of the
// flags is set.
// 0x00000001412775D0
Message_14117BF30* sub_00000001412775D0(Message_14117BF30* pMessage, unsigned int nFlags)
{
    pMessage->pVtbl = g_00000001417EB940;
    void* pBuffer = pMessage->pBuffer;
    IAllocator* pAllocator = GetAllocator();
    if (pBuffer)
        pAllocator->Free(pBuffer);
    sub_0000000140A7CCF0(&pMessage->pMetadata);
    pMessage->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pMessage);
    return pMessage;
}
