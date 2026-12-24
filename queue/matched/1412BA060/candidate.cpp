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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001416684E0[];   // 0x00000001416684E0
void sub_00000001412BAC40(void* pMember);   // 0x00000001412BAC40
void sub_00000001412B9BB0(void* pMember);   // 0x00000001412B9BB0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Shared_1412BA060
{
    virtual void Destroy(int nFlags);
    char unk0x08[0x10];
    int nUses;                              // 0x18
};
struct First_1412BA060
{
    char aData[0x20];
    ~First_1412BA060() { sub_00000001412B9BB0(this); }
};
struct Base_1412BA060
{
    const void* pVtbl;                      // 0x00
    First_1412BA060 tFirst;               // 0x08

    ~Base_1412BA060() { pVtbl = g_00000001416684E0; }
};
struct Second_1412BA060
{
    char aData[0xA0];
    ~Second_1412BA060() { sub_00000001412BAC40(this); }
};
struct Holder_1412BA060
{
    Second_1412BA060 tSecond;             // 0x00
    Shared_1412BA060* pShared;            // 0xA0

    ~Holder_1412BA060()
    {
        Shared_1412BA060* p = pShared;
        if (p)
        {
            --p->nUses;
            if (p->nUses <= 0)
                p->Destroy(1);
        }
        pShared = nullptr;
    }
};
struct Part_1412BA060 : Base_1412BA060
{
    Holder_1412BA060 tHolder;             // 0x28
};

struct Object_1412BA060
{
    void* p00;                              // 0x00
    Part_1412BA060 tPart;                 // 0x08
};

// 0x00000001412BA060
Object_1412BA060* sub_00000001412BA060(Object_1412BA060* pObject, unsigned int nFlags)
{
    pObject->tPart.~Part_1412BA060();
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
