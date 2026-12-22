// Scalar deleting destructor: destroys the part at 0x30.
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

extern const char g_00000001417AEA48[];   // 0x00000001417AEA48
extern const char g_0000000141718768[];   // 0x0000000141718768
void sub_0000000140EEC4F0(void* pPart);   // 0x0000000140EEC4F0
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001407E9A20(void* pMember);   // 0x00000001407E9A20
// iblis: differs this unit's own view of the types; same registers and sizes
struct Member_140EE9180
{
    void* p;

    ~Member_140EE9180() { sub_00000001407E9A20(this); }
};
// A part with a destructor of its own and a member behind it.
struct Part_140EE9180
{
    char aData[0xC0];                       // 0x00
    Member_140EE9180 tMember;             // 0xC0

    ~Part_140EE9180() { sub_0000000140EEC4F0(this); }
};

struct Object_140EE9180
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x28];
    Part_140EE9180 tPart;                 // 0x30
};

// 0x0000000140EE9180
Object_140EE9180* sub_0000000140EE9180(Object_140EE9180* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417AEA48;
    pObject->tPart.~Part_140EE9180();
    pObject->pVtbl = g_0000000141718768;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
