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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Owner_141305810;
void sub_0000000141305810(Owner_141305810* pThis, unsigned long long nKey);   // 0x0000000141305810
struct Map_140063F50;
void sub_0000000140063F50(Map_140063F50* pMap);   // 0x0000000140063F50
struct Map_1404D6EC0;
void sub_00000001404D6EC0(Map_1404D6EC0* pMap);   // 0x00000001404D6EC0
struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120

extern const char g_000000014170B498[];   // 0x000000014170B498
extern const char g_000000014170B5A0[];   // 0x000000014170B5A0
extern const char g_0000000141672B70[];   // 0x0000000141672B70
extern const char g_00000001416CBEB8[];   // 0x00000001416CBEB8

struct Object_1412ACB90
{
    const void* pVtbl;                      // 0x00
    const void* pVtbl08;                    // 0x08
    char unk0x10[0x20 - 0x10];
    Owner_141305810* pOwner;                // 0x20
    const void* pVtbl28;                    // 0x28
    char unk0x30[0x38 - 0x30];
    char tTable38[0x70 - 0x38];             // 0x38
    void* pBuffer;                          // 0x68
    unsigned long long nSize;               // 0x70
    long long nCapacity;                    // 0x78
    char tMap80[0xB0 - 0x88];               // 0x80
    char tMemberA8[1];                      // 0xA8
};

// Scalar deleting destructor: leaves its owner, destroys its members, then frees the object when bit 0 is set.
// 0x00000001412ACB90
Object_1412ACB90* sub_00000001412ACB90(Object_1412ACB90* pThis, unsigned int nFlags)
{
    pThis->pVtbl = g_000000014170B498;
    pThis->pVtbl08 = g_000000014170B5A0;
    sub_0000000141305810(pThis->pOwner, (unsigned long long)&pThis->pVtbl08);
    sub_0000000140063F50((Map_140063F50*)pThis->tMemberA8);
    sub_00000001404D6EC0((Map_1404D6EC0*)pThis->tMap80);
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pBuffer;
        sub_0000000140B3AC60()->Free(pMemory);
        pThis->pBuffer = nullptr;
    }
    Member_14006EFD0((D2BucketTable*)pThis->tTable38);
    pThis->pVtbl28 = g_0000000141672B70;
    pThis->pVtbl = g_00000001416CBEB8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
