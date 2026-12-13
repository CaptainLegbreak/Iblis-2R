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

struct Owner_1403269E0
{
    char aUnk00[0x80];
    char tBase[1];                              // 0x80
};

void sub_00000001403231B0(Owner_1403269E0* pObject);   // 0x00000001403231B0

// Scalar deleting destructor entered through the base at +0x80: destroys the object, then frees it when bit 0 is set.
// 0x00000001403269E0
Owner_1403269E0* sub_00000001403269E0(char* pBase, unsigned int nFlags)
{
    Owner_1403269E0* pObject = reinterpret_cast<Owner_1403269E0*>(pBase - 0x80);
    sub_00000001403231B0(pObject);
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
