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
extern const char g_00000001417F5500[];   // 0x00000001417F5500
void sub_0000000140713320();   // 0x0000000140713320

struct Msg_00000001412BDCC0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
    unsigned aHasBits[1];               // 0x10
    int nCachedSize;                    // 0x14
    ProtoString_1413B9650* pStr1;       // 0x18
    ProtoString_1413B9650* pStr2;       // 0x20
    void* p28;                          // 0x28
    ProtoString_1413B9650* pStr3;       // 0x30
    bool b38;                           // 0x38
    bool b39;                           // 0x39
    unsigned char aPad3A[6];            // 0x3A

    Msg_00000001412BDCC0() : pVtbl(g_00000001417F5500), pMetadata(0)
    {
        sub_0000000140713320();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        nCachedSize = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
        pStr1 = pEmpty;
        pStr2 = pEmpty;
        pStr3 = pEmpty;
        p28 = 0;
        b38 = false;
        b39 = false;
    }
};

// 0x00000001412BDCC0
Msg_00000001412BDCC0* sub_00000001412BDCC0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_00000001412BDCC0), 0x10);
    return pMemory ? new (pMemory) Msg_00000001412BDCC0() : 0;
}
