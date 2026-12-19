typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Msg_0000000140733420;
void sub_00000001407333C0(Msg_0000000140733420* pThis);   // 0x00000001407333C0
extern const char g_000000014174D438[];   // 0x000000014174D438

struct Msg_0000000140733420
{
    const void* pVtbl;      // 0x00
    void* pMetadata;        // 0x08
    void* _unk10[2];        // 0x10
    void* pField_20;        // 0x20
    void* pField_28;        // 0x28
    void* _unk30[3];        // 0x30
    void* pField_48;        // 0x48
    void* pField_50;        // 0x50
    void* pField_58;        // 0x58
    void* pField_60;        // 0x60
    void* _unk68[6];        // 0x68

    Msg_0000000140733420()
        : pVtbl(g_000000014174D438), pMetadata(0), pField_20(0), pField_28(0),
          pField_48(0), pField_50(0), pField_58(0), pField_60(0)
    {
        sub_00000001407333C0(this);
    }
};

// 0x0000000140733420
Msg_0000000140733420* sub_0000000140733420()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Msg_0000000140733420), 0x10);
    return pMemory ? new (pMemory) Msg_0000000140733420() : 0;
}
