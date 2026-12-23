extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
extern const char g_00000001417AFBF8[];   // 0x00000001417AFBF8
extern const char g_00000001417560E8[];   // 0x00000001417560E8

inline void Free_140F02B00(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_140F02B00
{
    void* p;
    ~Buffer_140F02B00()
    {
        if (p)
        {
            Free_140F02B00(p);
            p = 0;
        }
    }
};

struct Shared_140F02B00
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_140F02B00
{
    Shared_140F02B00* p;
    ~Ref_140F02B00()
    {
        Shared_140F02B00* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_140F02B00(pShared);
        }
    }
};

// A counted object that frees itself.
struct Resource_140F02B00
{
    virtual void Slot0();
    virtual void Free();
    long volatile nRefs;                    // 0x08
};
struct Counted_140F02B00
{
    Resource_140F02B00* p;
    ~Counted_140F02B00()
    {
        Resource_140F02B00* pResource = p;
        if (pResource && _InterlockedExchangeAdd(&pResource->nRefs, -1) == 1)
            pResource->Free();
    }
};

struct Object_140F02B00
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    char t18[8];                    // 0x18
    char unk0x20[0x30];
    Counted_140F02B00 t50;                  // 0x50
    char t58[8];                    // 0x58
    char unk0x60[0x8];
    char t68[8];                    // 0x68
    char unk0x70[0x8];
    Counted_140F02B00 t78;                  // 0x78
    char unk0x80[0x38];
    Buffer_140F02B00 tB8;                   // 0xB8
    char unk0xC0[0x10];
    Buffer_140F02B00 tD0;                   // 0xD0
    char unk0xD8[0x10];
    Buffer_140F02B00 tE8;                   // 0xE8
    char unk0xF0[0x10];
    Buffer_140F02B00 t100;                  // 0x100
    char unk0x108[0x10];
    Buffer_140F02B00 t118;                  // 0x118
    char unk0x120[0x10];
    Buffer_140F02B00 t130;                  // 0x130
    char unk0x138[0x18];
    Ref_140F02B00 t150;                     // 0x150
    Ref_140F02B00 t158;                     // 0x158
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x0000000140F02B00
void sub_0000000140F02B00(Object_140F02B00* pThis)
{
    pThis->pVtbl = g_00000001417AFBF8;
    pThis->t158.~Ref_140F02B00();
    pThis->t150.~Ref_140F02B00();
    pThis->t130.~Buffer_140F02B00();
    pThis->t118.~Buffer_140F02B00();
    pThis->t100.~Buffer_140F02B00();
    pThis->tE8.~Buffer_140F02B00();
    pThis->tD0.~Buffer_140F02B00();
    pThis->tB8.~Buffer_140F02B00();
    pThis->t78.~Counted_140F02B00();
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->t68);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->t58);
    pThis->t50.~Counted_140F02B00();
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->t18);
}
