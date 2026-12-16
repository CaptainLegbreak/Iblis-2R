extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
// Creates an empty message (a string field set to the shared empty string and one bool) from the default allocator.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417F5FC8[];   // 0x00000001417F5FC8
void sub_0000000140713320();   // 0x0000000140713320

struct Message_1412C23C0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    bool bFlag;                             // 0x20
};

inline Message_1412C23C0* Construct(void* pMemory)
{
    Message_1412C23C0* pMessage = static_cast<Message_1412C23C0*>(pMemory);
    pMessage->pVtbl = g_00000001417F5FC8;
    pMessage->pMetadata = nullptr;
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pMessage->nCachedSize = 0;
    pMessage->pName = pEmpty;
    pMessage->bFlag = true;
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    return pMessage;
}

// 0x00000001412C23C0
Message_1412C23C0* sub_00000001412C23C0()
{
    void* pMemory = GetAllocator()->Alloc(0x28, 0x10);
    return pMemory ? Construct(pMemory) : nullptr;
}
