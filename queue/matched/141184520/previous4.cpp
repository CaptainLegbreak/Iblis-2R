extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001417CB580[];   // 0x00000001417CB580
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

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
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Msg_0000000141184520
{
    Msg_0000000141184520() : pVtbl((char*)g_00000001417CB580), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pFirst = pEmpty;
        pSecond = pEmpty;
        n28 = 0;
    }

    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned aHasBits[1];                   // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pFirst;          // 0x18
    ProtoString_1413B9650* pSecond;         // 0x20
    int n28;                                // 0x28
};
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8

// Allocates a two-string protobuf message from the default allocator and constructs it empty.
// 0x0000000141184520
Msg_0000000141184520* sub_0000000141184520()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    void* pMemory = pAllocator->Alloc(0x30, 0x10);
    return pMemory ? new (pMemory) Msg_0000000141184520() : nullptr;
}
