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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A text buffer with inline storage; the top bit of nCapacity marks text it doesn't own.
struct Text_140133B10
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0xA8];                     // 0x18

    ~Text_140133B10()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

Text_140133B10* sub_0000000140091DD0(Text_140133B10* pOut);   // 0x0000000140091DD0

struct Instance_1415221C0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};
void sub_00000001405F42B0(Instance_1415221C0* pThis, const char* szText, int nFlags);   // 0x00000001405F42B0
void sub_00000001401356F0(void* pUnused, Instance_1415221C0* pNew);   // 0x00000001401356F0

struct D2StateStrc
{
    char pad0x00[0xD0];
    void* pPanel;                           // 0xD0
};
extern D2StateStrc* g_0000000141E076A8;   // 0x0000000141E076A8
void sub_00000001405ED370(void* p, bool b);   // 0x00000001405ED370

extern unsigned long long g_0000000141DEBBA0;   // 0x0000000141DEBBA0

// Rebuilds the installed instance from the current text when the (obfuscated) setting is on, or clears it,
// then refreshes the panel.
// 0x0000000140133B10
void sub_0000000140133B10()
{
    Instance_1415221C0* pInstance = (Instance_1415221C0*)((g_0000000141DEBBA0 ^ 0xE0A9CE9A68C4DDF4ull) + 0x2E146168FAE811E3ull);
    if (pInstance)
    {
        Text_140133B10 tText;
        const char* szText = sub_0000000140091DD0(&tText)->pData;
        pInstance = (Instance_1415221C0*)GetAllocator()->Alloc(0x10, 0x10);
        if (pInstance)
        {
            pInstance->p00 = nullptr;
            pInstance->p08 = nullptr;
            sub_00000001405F42B0(pInstance, szText, 0);
        }
        else
        {
            pInstance = nullptr;
        }
        sub_00000001401356F0(nullptr, pInstance);
    }
    else
    {
        sub_00000001401356F0(nullptr, nullptr);
    }
    sub_00000001405ED370(g_0000000141E076A8->pPanel, true);
}
