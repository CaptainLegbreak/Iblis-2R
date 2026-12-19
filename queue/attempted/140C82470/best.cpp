extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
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
extern const char g_000000014174E620[];   // 0x000000014174E620
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

struct Child_140C82470
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;          // 0x18
    ProtoString_1413B9650* pSecond;         // 0x20
    ProtoString_1413B9650* pThird;          // 0x28
    bool b30;                               // 0x30
    bool b31;                               // 0x31
};

inline Child_140C82470* Construct(void* pMemory)
{
    Child_140C82470* pMessage = static_cast<Child_140C82470*>(pMemory);
    pMessage->pVtbl = g_000000014174E620;
    pMessage->pMetadata = nullptr;
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pMessage->nHasBits = 0;
    pMessage->nCachedSize = 0;
    pMessage->pFirst = pEmpty;
    pMessage->pSecond = pEmpty;
    pMessage->pThird = pEmpty;
    pMessage->b30 = false;
    pMessage->b31 = false;
    return pMessage;
}

struct Message_140C82470
{
    char aPad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char aPad14[0x28 - 0x14];
    Child_140C82470* pChild;                // 0x28

    Child_140C82470* MutableChild();
};

// Sets the child's has-bit and returns the child message, creating an empty one from the default allocator first.
// 0x0000000140C82470
Child_140C82470* Message_140C82470::MutableChild()
{
    nHasBits |= 4;
    if (!pChild)
    {
        void* pMemory = GetAllocator()->Alloc(0x38, 0x10);
        pChild = pMemory ? Construct(pMemory) : nullptr;
    }
    return pChild;
}
