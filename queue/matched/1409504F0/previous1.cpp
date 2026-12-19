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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_00000001408F7D90(void* pMember);   // 0x00000001408F7D90
// iblis: differs the member is passed in rcx

struct Owner_1409504F0
{
    void* pVtbl;                            // 0x00
    void* pMember;                          // 0x08
};

// Scalar deleting destructor: releases the member at 0x08, then frees through the default allocator when bit 0 is set.
// 0x00000001409504F0
Owner_1409504F0* sub_00000001409504F0(Owner_1409504F0* pObject, unsigned int nFlags)
{
    if (pObject->pMember)
        sub_00000001408F7D90(pObject->pMember);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
