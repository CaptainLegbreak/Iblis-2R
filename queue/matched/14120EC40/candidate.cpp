
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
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

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Owned;
struct Object
{
    const void* pVtbl;
    char aMembers[0x10];
    struct Owned* pOwned;   // 0x18
    char aField20[0x10];    // 0x20
};
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406D70E0
{
    ~Array_1406D70E0();   // 0x00000001406D70E0
};

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
struct Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
extern const char g_0000000141701B58[];   // 0x0000000141701B58
extern Object* g_0000000141D211A0;   // 0x0000000141D211A0
// iblis: differs the default instance of this message, compared with the object being destroyed

// Scalar deleting destructor of a generated message: deletes the owned submessage unless this is the default instance, destroys the
// members, then frees the object when bit 0 of the flags is set.
// 0x000000014120EC40
Object* sub_000000014120EC40(Object* pObject, unsigned int nFlags)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pObject != g_0000000141D211A0)
    {
        pObject->pVtbl = g_0000000141701B58;
        if (pObject->pOwned)
            pObject->pOwned->DeletingDestructor(1);
    }
    else
        pObject->pVtbl = g_0000000141701B58;
    ((Array_1406D70E0*)(pObject->aField20))->~Array_1406D70E0();
    sub_0000000140A02FE0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
