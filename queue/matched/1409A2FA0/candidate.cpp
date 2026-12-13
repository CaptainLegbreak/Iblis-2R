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
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Object_00000001409A2FA0;
void sub_0000000140855A40(Object_00000001409A2FA0* pObject);   // 0x0000000140855A40

struct Owner_00000001409A2FA0
{
    Object_00000001409A2FA0* pObject;       // 0x00
};

// Releases the owned object: clears the pointer, destroys the object and frees it.
// 0x00000001409A2FA0
Owner_00000001409A2FA0* sub_00000001409A2FA0(Owner_00000001409A2FA0* pThis)
{
    Object_00000001409A2FA0* pObject = pThis->pObject;
    pThis->pObject = nullptr;
    if (pObject)
    {
        sub_0000000140855A40(pObject);
        GetAllocator()->Free(pObject);
    }
    return pThis;
}
