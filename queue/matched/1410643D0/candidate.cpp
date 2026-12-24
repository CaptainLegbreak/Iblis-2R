// 0x00000001410643D0: scalar deleting destructor: sets the vtable, clears and frees the element array at 0x10, then frees the object when bit 0 is set.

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

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Array_14106FEC0;
struct Array_141070150;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0
void sub_0000000141070150(Array_141070150* pArray);   // 0x0000000141070150

struct Object_1410643D0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[8];
    char tArray[0x18];                      // 0x10
};
extern const char g_00000001416D2860[];   // 0x00000001416D2860

// 0x00000001410643D0
Object_1410643D0* sub_00000001410643D0(Object_1410643D0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416D2860;
    sub_000000014106FEC0((Array_14106FEC0*)pObject->tArray);
    sub_0000000141070150((Array_141070150*)pObject->tArray);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
