// 0x000000014120C6E0  scalar deleting destructor of a generated protobuf message: clears its oneof (cases 3 to 8
// hold an owned message), deletes its submessage unless this is the default instance, destroys the metadata and
// frees the object when bit 0 of the flags is set. Plain-function form over the vtable stores, like the verified
// 0x140B9D430 and 0x140F6DCE0.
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

struct Owned_0000000140B9D430
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Object
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_0000000140B9D430* pOwned;         // 0x18
    char aUnk20[0x08];
    Owned_0000000140B9D430* pValue;         // 0x28  the oneof's message, for cases 3 to 8
    int nValueCase;                         // 0x30
};
extern Object* g_0000000141D21198;   // 0x0000000141D21198
// iblis: differs the default instance of this message, compared with the object being destroyed
extern const char g_0000000141701A28[];   // 0x0000000141701A28
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// 0x000000014120C6E0
Object* sub_000000014120C6E0(Object* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_0000000141701A28;
    if (pThis->nValueCase)
    {
        switch (pThis->nValueCase)
        {
        case 3:
            if (pThis->pValue)
                pThis->pValue->DeletingDestructor(1);
            break;
        case 4:
            if (pThis->pValue)
                pThis->pValue->DeletingDestructor(1);
            break;
        case 5:
            if (pThis->pValue)
                pThis->pValue->DeletingDestructor(1);
            break;
        case 6:
            if (pThis->pValue)
                pThis->pValue->DeletingDestructor(1);
            break;
        case 7:
            if (pThis->pValue)
                pThis->pValue->DeletingDestructor(1);
            break;
        case 8:
            if (pThis->pValue)
                pThis->pValue->DeletingDestructor(1);
            break;
        }
        pThis->nValueCase = 0;
    }
    if (pThis != g_0000000141D21198 && pThis->pOwned)
        pThis->pOwned->DeletingDestructor(1);
    sub_0000000140A02FE0(&pThis->aMembers[0x0]);
    pThis->pVtbl = g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
