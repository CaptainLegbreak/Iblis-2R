struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern char g_00000001416E0E48[];   // 0x00000001416E0E48

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Child_14107F620
{
    const void* const* pVtable;   // 0x00
    void* p08;                    // 0x08
    void* p10;                    // 0x10
    void* p18;                    // 0x18
    void* p20;                    // 0x20
    void* p28;                    // 0x28
    void* p30;                    // 0x30

    Child_14107F620()
    {
        pVtable = (const void* const*)g_00000001416E0E48;
        p08 = 0;
        p20 = 0;
        p28 = 0;
        p10 = 0;
        p18 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Message_14107F620
{
    void* pVtable;                 // 0x00
    void* p08;                     // 0x08
    unsigned int nHasBits;         // 0x10
    unsigned char pad14[0x28 - 0x14];
    Child_14107F620* pChild;       // 0x28
};

// Protobuf mutable accessor: marks the field present and creates the child message on first use.
// 0x000000014107F620
Child_14107F620* sub_000000014107F620(Message_14107F620* pThis)
{
    pThis->nHasBits |= 4;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Alloc(0x38, 0x10);
        pThis->pChild = new (pMemory) Child_14107F620;
    }
    return pThis->pChild;
}
