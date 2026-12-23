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

extern const char g_00000001417BDC10[];   // 0x00000001417BDC10
extern const char g_00000001417BFE40[];   // 0x00000001417BFE40

struct Array_1410F41A0;
struct Array_1410F4430;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0
void sub_00000001410F4430(Array_1410F4430* pArray);   // 0x00000001410F4430
struct Table_1410F6CA0
{
    void Destroy();   // 0x00000001410F6CA0
};
struct Table_1410F6FD0
{
    void Destroy();   // 0x00000001410F6FD0
};

struct Object_1410F5940
{
    const void* volatile pVtbl;             // 0x00; volatile stands in for the compiler-written derived then base vptr stores
    char unk0x08[8];
    char aArray[0x18];                      // 0x10
    char aFirst[0x20];                      // 0x28
    char aSecond[1];                        // 0x48
};

// Scalar deleting destructor: destroys the members at 0x48 and 0x28, then the base's array at 0x10, and frees the object when bit 0 of the flags is set.
// 0x00000001410F5940
Object_1410F5940* sub_00000001410F5940(Object_1410F5940* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417BDC10;
    ((Table_1410F6CA0*)(pObject->aSecond))->Destroy();
    ((Table_1410F6FD0*)(pObject->aFirst))->Destroy();
    pObject->pVtbl = g_00000001417BFE40;
    sub_00000001410F41A0((Array_1410F41A0*)pObject->aArray);
    sub_00000001410F4430((Array_1410F4430*)pObject->aArray);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
