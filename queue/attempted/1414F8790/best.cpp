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
struct Object_1414F8790
{
    char _unk0x0[0x90];
};
void sub_00000001414F85C0(Object_1414F8790* pObject);   // 0x00000001414F85C0

// Scalar deleting destructor reached through a secondary base at +0x90: destroys the full object, then frees it when bit 0 is set.
// 0x00000001414F8790
Object_1414F8790* sub_00000001414F8790(char* pThis, unsigned int nFlags)
{
    Object_1414F8790* pObject = reinterpret_cast<Object_1414F8790*>(pThis - 0x90);
    sub_00000001414F85C0(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject != nullptr)
        {
            void** pVtbl = *(void***)pAllocator;
            ((void (*)(IAllocator*, void*))pVtbl[4])(pAllocator, pObject);
        }
    }
    return pObject;
}
