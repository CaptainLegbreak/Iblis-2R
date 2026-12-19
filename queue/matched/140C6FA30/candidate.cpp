struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned int nAlign);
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

extern const char g_00000001417320E0[];   // 0x00000001417320E0

struct Child_140C6FA30
{
    virtual void Destroy(unsigned int nFlags);
};
struct ChildData_140C6FA30
{
    const void* pVtbl;
    int nType;
    void* p10;
    void* p18;
    void* p20;
    int n28;
};
inline ChildData_140C6FA30* Construct_140C6FA30(ChildData_140C6FA30* p)
{
    p->nType = 7;
    p->pVtbl = g_00000001417320E0;
    p->p10 = nullptr;
    p->p18 = nullptr;
    p->p20 = nullptr;
    p->n28 = 0;
    return p;
}
struct Owner_140C6FA30
{
    unsigned char pad0[0x40];
    Child_140C6FA30* pChild;   // 0x40
    unsigned char bFlag;       // 0x48
    unsigned char pad49[0x17];
    int n60;                   // 0x60
};

// 0x0000000140C6FA30
void sub_0000000140C6FA30(Owner_140C6FA30* pThis)
{
    pThis->bFlag = 1;
    pThis->n60 = 0;
    void* pMemory = GetAllocator()->Allocate(0x30, 0x10);
    ChildData_140C6FA30* pNew = pMemory ? Construct_140C6FA30(static_cast<ChildData_140C6FA30*>(pMemory)) : nullptr;
    Child_140C6FA30* pOld = pThis->pChild;
    pThis->pChild = reinterpret_cast<Child_140C6FA30*>(pNew);
    if (pOld)
        pOld->Destroy(1);
}
