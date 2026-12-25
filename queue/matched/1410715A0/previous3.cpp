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

extern const char g_00000001416D0600[];   // 0x00000001416D0600
extern const char g_00000001416D2860[];   // 0x00000001416D2860

struct Array_14106FEC0;
struct Array_141070150;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0
void sub_0000000141070150(Array_141070150* pArray);   // 0x0000000141070150
struct Table_141072900
{
    void Destroy();   // 0x0000000141072900
};
struct Table_141072C30
{
    void Destroy();   // 0x0000000141072C30
};

struct Object_1410715A0
{
    const void* volatile pVtbl;             // 0x00; volatile stands in for the compiler-written derived then base vptr stores
    char unk0x08[8];
    char aArray[0x18];                      // 0x10
    char aFirst[0x20];                      // 0x28
    char aSecond[1];                        // 0x48
};

// Scalar deleting destructor: destroys the members at 0x48 and 0x28, then the base's array at 0x10, and frees the object when bit 0 of the flags is set.
// 0x00000001410715A0
Object_1410715A0* sub_00000001410715A0(Object_1410715A0* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416D0600;
    ((Table_141072900*)(pObject->aSecond))->Destroy();
    ((Table_141072C30*)(pObject->aFirst))->Destroy();
    pObject->pVtbl = g_00000001416D2860;
    sub_000000014106FEC0((Array_14106FEC0*)pObject->aArray);
    sub_0000000141070150((Array_141070150*)pObject->aArray);
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
