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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_00000001417BDE18[];   // 0x00000001417BDE18
extern const char g_00000001417BFE40[];   // 0x00000001417BFE40

struct Array_1410F41A0;
struct Array_1410F4430;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0
void sub_00000001410F4430(Array_1410F4430* pArray);   // 0x00000001410F4430
struct Object_1410FA9C0;
void sub_00000001410FA9C0(Object_1410FA9C0** ppObject);   // 0x00000001410FA9C0

struct IObject_1410FA0E0
{
    virtual void Destroy(int nFlags);
};

struct Object_1410FA0E0
{
    const void* volatile pVtbl;             // 0x00
    char unk0x08[8];
    char aArray[0x18];                      // 0x10
    char aFirst[0x18];                      // 0x28
    char aSecond[8];                        // 0x40
    IObject_1410FA0E0* pAt48;               // 0x48
};

// Scalar deleting destructor: virtual-destroys the pointer at 0x48, destroys the members at 0x40, 0x28 and 0x10,
// then frees the object when bit 0 of the flags is set.
// 0x00000001410FA0E0
Object_1410FA0E0* sub_00000001410FA0E0(Object_1410FA0E0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417BDE18;
    if (pObject->pAt48)
        pObject->pAt48->Destroy(1);
    sub_00000001410FA9C0((Object_1410FA9C0**)pObject->aSecond);
    sub_00000001410F4430(reinterpret_cast<Array_1410F4430*>(pObject->aFirst));
    pObject->pVtbl = g_00000001417BFE40;
    sub_00000001410F41A0(reinterpret_cast<Array_1410F41A0*>(pObject->aArray));
    sub_00000001410F4430(reinterpret_cast<Array_1410F4430*>(pObject->aArray));
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
