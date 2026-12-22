struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
static DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
static IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417614A0[];   // 0x00000001417614A0

struct Object_1409B7350
{
    const void* pVtbl;                          // 0x000
    char unk0x008[0x120 - 0x8];
    void* p120;                                 // 0x120
};

void* sub_00000001409B73E0(Object_1409B7350* pObject);   // 0x00000001409B73E0
void sub_00000001409B7940(void* pUnused, void* pEntry);   // 0x00000001409B7940
// iblis: differs this unit uses the type it needs of it
void sub_00000001409B3810(Object_1409B7350* pObject);   // 0x00000001409B3810

// Scalar deleting destructor.
// 0x00000001409B7350
Object_1409B7350* sub_00000001409B7350(Object_1409B7350* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417614A0;
    if (pObject->p120)
    {
        sub_00000001409B7940(nullptr, sub_00000001409B73E0(pObject));
        pObject->p120 = nullptr;
    }
    sub_00000001409B3810(pObject);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
