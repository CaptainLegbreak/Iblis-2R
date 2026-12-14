// Creates an empty 0x28-byte message on the default heap: vtable, no metadata or has-bits, the shared empty
// string and a zero cached size.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_000000014174E958[];   // 0x000000014174E958
void sub_0000000140713320();   // 0x0000000140713320

struct Message_14073EEA0
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    unsigned long long n10;                 // 0x10
    ProtoString_1413B9650* pText;           // 0x18
    int nCachedSize;                        // 0x20

    Message_14073EEA0() : pVtbl(g_000000014174E958), p08(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        _ReadWriteBarrier();
        n10 = 0;
        pText = pEmpty;
        nCachedSize = 0;
    }
};

// 0x000000014073EEA0
Message_14073EEA0* sub_000000014073EEA0()
{
    void* pMemory = GetAllocator()->Alloc(0x28, 0x10);
    return pMemory ? new (pMemory) Message_14073EEA0() : 0;
}
