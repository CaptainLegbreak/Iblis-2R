// 0x00000001410E86A0: scalar deleting destructor: sets the vtable, clears and frees the element array at 0x10, then frees the object when bit 0 is set.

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

struct Array_1410F41A0;
struct Array_1410F4430;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0
void sub_00000001410F4430(Array_1410F4430* pArray);   // 0x00000001410F4430

struct Object_1410E86A0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[8];
    char tArray[0x18];                      // 0x10
};
extern const char g_00000001417BFE40[];   // 0x00000001417BFE40

// 0x00000001410E86A0
Object_1410E86A0* sub_00000001410E86A0(Object_1410E86A0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001417BFE40;
    sub_00000001410F41A0((Array_1410F41A0*)pObject->tArray);
    sub_00000001410F4430((Array_1410F4430*)pObject->tArray);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
