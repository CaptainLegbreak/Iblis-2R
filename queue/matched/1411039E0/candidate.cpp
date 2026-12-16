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
extern char g_00000001417CE248[];   // 0x00000001417CE248

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Child_1411039E0
{
    const void* const* pVtable;   // 0x00
    void* p08;                    // 0x08
    void* p10;                    // 0x10
    void* p18;                    // 0x18
    void* p20;                    // 0x20
    void* p28;                    // 0x28
    void* p30;                    // 0x30

    Child_1411039E0()
    {
        pVtable = (const void* const*)g_00000001417CE248;
        p08 = 0;
        p20 = 0;
        p28 = 0;
        p10 = 0;
        p18 = 0;
    }
};

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Message_1411039E0
{
    void* pVtable;                 // 0x00
    void* p08;                     // 0x08
    unsigned int nHasBits;         // 0x10
    unsigned char pad14[0x28 - 0x14];
    Child_1411039E0* pChild;       // 0x28
};

// Protobuf mutable accessor: marks the field present and creates the child message on first use.
// 0x00000001411039E0
Child_1411039E0* sub_00000001411039E0(Message_1411039E0* pThis)
{
    pThis->nHasBits |= 4;
    if (!pThis->pChild)
    {
        void* pMemory = GetAllocator()->Alloc(0x38, 0x10);
        pThis->pChild = new (pMemory) Child_1411039E0;
    }
    return pThis->pChild;
}
