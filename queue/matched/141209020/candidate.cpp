typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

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
extern const char g_00000001417DD020[];   // 0x00000001417DD020
void sub_0000000140713320();   // 0x0000000140713320

struct Msg_0000000141209020
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    ProtoString_1413B9650* pStr;        // 0x20
    int n28;                            // 0x28
    int nPad2C;                         // 0x2C

    Msg_0000000141209020() : pVtbl(g_00000001417DD020), pMetadata(0)
    {
        sub_0000000140713320();
        pStr = g_0000000141DEAF58;
        nCachedSize = 0;
        n18 = 0;
        n1C = 0;
        n28 = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
};

// 0x0000000141209020
Msg_0000000141209020* sub_0000000141209020()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_0000000141209020), 0x10);
    return pMemory ? new (pMemory) Msg_0000000141209020() : 0;
}
