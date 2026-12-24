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

extern const char g_00000001416D0808[];   // 0x00000001416D0808
extern const char g_00000001416D2860[];   // 0x00000001416D2860

struct Array_14106FEC0;
struct Array_141070150;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0
void sub_0000000141070150(Array_141070150* pArray);   // 0x0000000141070150
struct Object_141076620;
void sub_0000000141076620(Object_141076620** ppObject);   // 0x0000000141076620

struct IObject_141075D40
{
    virtual void Destroy(int nFlags);
};

struct Object_141075D40
{
    const void* volatile pVtbl;             // 0x00
    char unk0x08[8];
    char aArray[0x18];                      // 0x10
    char aFirst[0x18];                      // 0x28
    char aSecond[8];                        // 0x40
    IObject_141075D40* pAt48;               // 0x48
};

// Scalar deleting destructor: virtual-destroys the pointer at 0x48, destroys the members at 0x40, 0x28 and 0x10,
// then frees the object when bit 0 of the flags is set.
// 0x0000000141075D40
Object_141075D40* sub_0000000141075D40(Object_141075D40* pObject, unsigned int nFlags)
{
    pObject->pVtbl = g_00000001416D0808;
    if (pObject->pAt48)
        pObject->pAt48->Destroy(1);
    sub_0000000141076620((Object_141076620**)pObject->aSecond);
    sub_0000000141070150(reinterpret_cast<Array_141070150*>(pObject->aFirst));
    pObject->pVtbl = g_00000001416D2860;
    sub_000000014106FEC0(reinterpret_cast<Array_14106FEC0*>(pObject->aArray));
    sub_0000000141070150(reinterpret_cast<Array_141070150*>(pObject->aArray));
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
