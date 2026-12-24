// Scalar deleting destructor: destroys the member at +0x18, then frees through the default allocator when bit 0 is set.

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

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Owner_1410769E0
{
    char aUnk00[0x18];
    char tMember[1];                            // 0x18
};

struct Message_1411A2640;
void sub_00000001411A2640(Message_1411A2640* pMessage);   // 0x00000001411A2640

// 0x00000001410769E0
Owner_1410769E0* sub_00000001410769E0(Owner_1410769E0* pObject, unsigned int nFlags)
{
    sub_00000001411A2640((Message_1411A2640*)pObject->tMember);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
