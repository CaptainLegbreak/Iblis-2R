struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Owner_141394690;
void sub_0000000141394690(Owner_141394690* pThis, unsigned long long nKey);   // 0x0000000141394690
struct Map_140069240;
void sub_0000000140069240(Map_140069240* pMap);   // 0x0000000140069240
struct Map_140545710;
void sub_0000000140545710(Map_140545710* pMap);   // 0x0000000140545710
struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30

extern const char g_00000001417F8AC0[];   // 0x00000001417F8AC0
extern const char g_00000001417F8B80[];   // 0x00000001417F8B80
extern const char g_000000014175FD70[];   // 0x000000014175FD70
extern const char g_00000001417B9490[];   // 0x00000001417B9490

struct Object_141333660
{
    const void* pVtbl;                      // 0x00
    const void* pVtbl08;                    // 0x08
    char unk0x10[0x20 - 0x10];
    Owner_141394690* pOwner;                // 0x20
    const void* pVtbl28;                    // 0x28
    char unk0x30[0x38 - 0x30];
    char tTable38[0x68 - 0x38];             // 0x38
    void* pBuffer;                          // 0x68
    unsigned long long nSize;               // 0x70
    long long nCapacity;                    // 0x78
    char tMap80[0xA8 - 0x80];               // 0x80
    char tMemberA8[1];                      // 0xA8
};

// Scalar deleting destructor: leaves its owner, destroys its members, then frees the object when bit 0 is set.
// 0x0000000141333660
Object_141333660* sub_0000000141333660(Object_141333660* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_00000001417F8AC0;
    pThis->pVtbl08 = g_00000001417F8B80;
    sub_0000000141394690(pThis->pOwner, (unsigned long long)&pThis->pVtbl08);
    sub_0000000140069240((Map_140069240*)pThis->tMemberA8);
    sub_0000000140545710((Map_140545710*)pThis->tMap80);
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pBuffer;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pBuffer = nullptr;
    }
    Member_140079D20((D2BucketTable*)pThis->tTable38);
    pThis->pVtbl28 = g_000000014175FD70;
    pThis->pVtbl = g_00000001417B9490;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
