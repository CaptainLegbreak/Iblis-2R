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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A text buffer with inline storage; the top bit of nCapacity marks text it doesn't own.
struct Text_14015EF90
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0xA8];                     // 0x18

    ~Text_14015EF90()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

Text_14015EF90* sub_00000001400A26C0(Text_14015EF90* pOut);   // 0x00000001400A26C0

struct Instance_1415B0940
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};
void sub_0000000140663BF0(Instance_1415B0940* pThis, const char* szText, int nFlags);   // 0x0000000140663BF0
void sub_0000000140161930(void* pUnused, Instance_1415B0940* pNew);   // 0x0000000140161930

struct D2StateStrc
{
    char pad0x00[0xD0];
    void* pPanel;                           // 0xD0
};
extern D2StateStrc* g_0000000141EF6910;   // 0x0000000141EF6910
void sub_000000014065CCD0(void* p, bool b);   // 0x000000014065CCD0

extern unsigned long long g_00000001419E95B8;   // 0x00000001419E95B8

// Rebuilds the installed instance from the current text when the (obfuscated) setting is on, or clears it,
// then refreshes the panel.
// 0x000000014015EF90
void sub_000000014015EF90()
{
    Instance_1415B0940* pInstance = (Instance_1415B0940*)((g_00000001419E95B8 ^ 0xE0A9CE9A68C4DDF4ull) + 0x2E146168FAE811E3ull);
    if (pInstance)
    {
        Text_14015EF90 tText;
        const char* szText = sub_00000001400A26C0(&tText)->pData;
        pInstance = (Instance_1415B0940*)GetAllocator()->Alloc(0x10, 0x10);
        if (pInstance)
        {
            pInstance->p00 = nullptr;
            pInstance->p08 = nullptr;
            sub_0000000140663BF0(pInstance, szText, 0);
        }
        else
        {
            pInstance = nullptr;
        }
        sub_0000000140161930(nullptr, pInstance);
    }
    else
    {
        sub_0000000140161930(nullptr, nullptr);
    }
    sub_000000014065CCD0(g_0000000141EF6910->pPanel, true);
}
