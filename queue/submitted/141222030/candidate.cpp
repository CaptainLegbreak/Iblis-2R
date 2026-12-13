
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
struct Owned;
struct Object
{
    const void* pVtbl;
    char aMembers[0x10];
    struct Owned* pOwned;   // 0x18
    char aField20[0x10];    // 0x20
};
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
void sub_0000000140724520(void* pField);   // 0x0000000140724520

// Scalar deleting destructor (compiler-made in the original): destroys the members, then frees the object when bit 0
// of the flags is set.
struct Owned
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
extern const char g_00000001417E0AC0[];   // 0x00000001417E0AC0
// iblis: differs the default instance of this message, compared with the object being destroyed
extern Object* g_0000000141E0FF70;   // 0x0000000141E0FF70
// iblis: differs the default instance of this message, compared with the object being destroyed

// Scalar deleting destructor of a generated message: deletes the owned submessage unless this is the default instance, destroys the
// members, then frees the object when bit 0 of the flags is set.
// 0x0000000141222030
Object* sub_0000000141222030(Object* pObject, unsigned int nFlags)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pObject != g_0000000141E0FF70)
    {
        pObject->pVtbl = g_00000001417E0AC0;
        if (pObject->pOwned)
            pObject->pOwned->DeletingDestructor(1);
    }
    else
        pObject->pVtbl = g_00000001417E0AC0;
    sub_0000000140724520(pObject->aField20);
    sub_0000000140A7CCF0(&pObject->aMembers[0x0]);
    pObject->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pObject);
    return pObject;
}
