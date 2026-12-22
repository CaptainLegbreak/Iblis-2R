// Scalar deleting destructor: destroys the part at 0x08.
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141755610[];   // 0x0000000141755610
void sub_00000001413416E0(void* pMember);   // 0x00000001413416E0
void sub_0000000141340650(void* pMember);   // 0x0000000141340650
// iblis: differs this unit's own view of the types; same registers and sizes
struct Shared_141340B00
{
    virtual void Destroy(int nFlags);
    char unk0x08[0x10];
    int nUses;                              // 0x18
};
struct First_141340B00
{
    char aData[0x20];
    ~First_141340B00() { sub_0000000141340650(this); }
};
struct Base_141340B00
{
    const void* pVtbl;                      // 0x00
    First_141340B00 tFirst;               // 0x08

    ~Base_141340B00() { pVtbl = g_0000000141755610; }
};
struct Second_141340B00
{
    char aData[0xA0];
    ~Second_141340B00() { sub_00000001413416E0(this); }
};
struct Holder_141340B00
{
    Second_141340B00 tSecond;             // 0x00
    Shared_141340B00* pShared;            // 0xA0

    ~Holder_141340B00()
    {
        Shared_141340B00* p = pShared;
        if (p)
        {
            --p->nUses;
            if (p->nUses <= 0)
                p->Destroy(1);
        }
        pShared = nullptr;
    }
};
struct Part_141340B00 : Base_141340B00
{
    Holder_141340B00 tHolder;             // 0x28
};

struct Object_141340B00
{
    void* p00;                              // 0x00
    Part_141340B00 tPart;                 // 0x08
};

// 0x0000000141340B00
Object_141340B00* sub_0000000141340B00(Object_141340B00* pObject, unsigned int nFlags)
{
    pObject->tPart.~Part_141340B00();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
