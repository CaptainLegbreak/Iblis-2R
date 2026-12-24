struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned int nAlign);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141645A60[];   // 0x0000000141645A60

struct Child_140BF45E0
{
    virtual void Destroy(unsigned int nFlags);
};
struct ChildData_140BF45E0
{
    const void* pVtbl;
    int nType;
    void* p10;
    void* p18;
    void* p20;
    int n28;
};
inline ChildData_140BF45E0* Construct_140BF45E0(ChildData_140BF45E0* p)
{
    p->nType = 7;
    p->pVtbl = g_0000000141645A60;
    p->p10 = nullptr;
    p->p18 = nullptr;
    p->p20 = nullptr;
    p->n28 = 0;
    return p;
}
struct Owner_140BF45E0
{
    unsigned char pad0[0x40];
    Child_140BF45E0* pChild;   // 0x40
    unsigned char bFlag;       // 0x48
    unsigned char pad49[0x17];
    int n60;                   // 0x60
};

// 0x0000000140BF45E0
void sub_0000000140BF45E0(Owner_140BF45E0* pThis)
{
    pThis->bFlag = 1;
    pThis->n60 = 0;
    void* pMemory = GetAllocator()->Allocate(0x30, 0x10);
    ChildData_140BF45E0* pNew = pMemory ? Construct_140BF45E0(static_cast<ChildData_140BF45E0*>(pMemory)) : nullptr;
    Child_140BF45E0* pOld = pThis->pChild;
    pThis->pChild = reinterpret_cast<Child_140BF45E0*>(pNew);
    if (pOld)
        pOld->Destroy(1);
}
