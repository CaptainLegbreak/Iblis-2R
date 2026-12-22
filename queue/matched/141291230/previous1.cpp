// 0x0000000141291230  scalar deleting destructor of a generated protobuf message: clears its oneof (cases 3 to 8
// hold an owned message), deletes its submessage unless this is the default instance, destroys the metadata and
// frees the object when bit 0 of the flags is set. Plain-function form over the vtable stores, like the verified
// 0x140C18100 and 0x140FF1FB0.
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

struct Owned_0000000140C18100
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

struct Message_141291230
{
    const void* pVtbl;                      // 0x00
    char aMembers[0x10];                    // 0x08
    Owned_0000000140C18100* pOwned;         // 0x18
    char aUnk20[0x08];
    Owned_0000000140C18100* pValue;         // 0x28  the oneof's message, for cases 3 to 8
    int nValueCase;                         // 0x30
};
extern Message_141291230* g_0000000141E103A0;   // 0x0000000141E103A0
// iblis: differs the default instance of this message, compared with the object being destroyed
extern const char g_00000001417EF058[];   // 0x00000001417EF058
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// 0x0000000141291230
Message_141291230* sub_0000000141291230(Message_141291230* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417EF058;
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
    if (pThis != g_0000000141E103A0 && pThis->pOwned)
        pThis->pOwned->DeletingDestructor(1);
    sub_0000000140A7CCF0(&pThis->aMembers[0x0]);
    pThis->pVtbl = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
