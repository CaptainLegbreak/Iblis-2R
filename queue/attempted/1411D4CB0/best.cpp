typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
extern const char g_00000001417D4D30[];   // 0x00000001417D4D30
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

struct Repeated_1411D4CB0
{
    void* pData;
    long long nSize;
    int nCapacity;
    Repeated_1411D4CB0() : pData(0), nSize(0), nCapacity(0) {}
};

struct Msg_00000001411D4CB0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    void* p18;
    ProtoString_1413B9650* pName;
    void* p28;
    Repeated_1411D4CB0 tItems;
    long long n48;
    Msg_00000001411D4CB0() : pVtbl(g_00000001417D4D30), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* p = g_0000000141DEAF58;
        _ReadWriteBarrier();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pName = p;
        p18 = 0;
        p28 = 0;
        n48 = 0;
    }
};

// Creates the message in memory from the default allocator (its factory's create).
// 0x00000001411D4CB0
Msg_00000001411D4CB0* sub_00000001411D4CB0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_00000001411D4CB0), 0x10);
    return pMemory ? new (pMemory) Msg_00000001411D4CB0() : 0;
}
