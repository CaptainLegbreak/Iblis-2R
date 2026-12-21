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
extern const char g_00000001417E5868[];   // 0x00000001417E5868
ProtoString_1413B9650* sub_0000000140713320();   // 0x0000000140713320

struct Repeated_14124E4F0
{
    void* pElements;
    int n08;
    int n0C;
    int n10;
    Repeated_14124E4F0() : pElements(0), n08(0), n0C(0), n10(0) {}
};

struct Message_14124E4F0
{
    const void* pVtbl;
    void* pMetadata;
    unsigned aHasBits[1];
    int nCachedSize;
    ProtoString_1413B9650* p18;
    unsigned long long n20;
    unsigned long long n28;
    Repeated_14124E4F0 tRepeated30;
    unsigned long long n48;

    Message_14124E4F0() : pVtbl(g_00000001417E5868), pMetadata(0), tRepeated30()
    {
        sub_0000000140713320();
        p18 = g_0000000141DEAF58;
        _ReadWriteBarrier();
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        n20 = 0;
        n28 = 0;
        n48 = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept
    {
        return GetAllocator()->Allocate(nSize, 0x10);
    }
};

// 0x000000014124E4F0
Message_14124E4F0* sub_000000014124E4F0(const Message_14124E4F0* pThis)
{
    return new Message_14124E4F0;
}
