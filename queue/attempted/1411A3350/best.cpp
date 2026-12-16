typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
// non-original: barrier keeps the load of g_0000000141DEAF58 in rax and prevents hoisting the return move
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
extern const char g_00000001417CEE00[];   // 0x00000001417CEE00
void sub_0000000140713320();   // 0x0000000140713320

struct Msg_00000001411A3350
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pStr;        // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    int n30;                            // 0x30
    int nPad34;                         // 0x34

    Msg_00000001411A3350() : pVtbl(g_00000001417CEE00), pMetadata(0), p20(0), p28(0), n30(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        _ReadWriteBarrier();
        aHasBits[0] = 0;
        nCachedSize = 0;
        _ReadWriteBarrier();
        pStr = pEmpty;
    }

    Msg_00000001411A3350* New() const;
};

// 0x00000001411A3350
Msg_00000001411A3350* Msg_00000001411A3350::New() const
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_00000001411A3350), 0x10);
    return pMemory ? new (pMemory) Msg_00000001411A3350() : 0;
}
