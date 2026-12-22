extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Counted_1407E6130;
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd);   // 0x00000001407E6130
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
void sub_00000001407ECCF0(void* pMember);   // 0x00000001407ECCF0
extern const char g_0000000141755E60[];   // 0x0000000141755E60
extern const char g_00000001417560E8[];   // 0x00000001417560E8

inline void Free_1407E8A00(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Buffer_1407E8A00
{
    void* p;
    ~Buffer_1407E8A00()
    {
        if (p)
        {
            Free_1407E8A00(p);
            p = 0;
        }
    }
};

struct Shared_1407E8A00
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_1407E8A00
{
    Shared_1407E8A00* p;
    ~Ref_1407E8A00()
    {
        Shared_1407E8A00* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_1407E8A00(pShared);
        }
    }
};

struct Array_1407E8A00
{
    void* p;
    int n;
    ~Array_1407E8A00()
    {
        if (p)
        {
            sub_00000001407E6130((Counted_1407E6130**)p, 0, n);
            if (p)
            {
                Free_1407E8A00(p);
                p = 0;
            }
        }
    }
};

struct Object_1407E8A00
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    char t18[8];                    // 0x18
    char unk0x20[0x30];
    Ref_1407E8A00 t50;                      // 0x50
    char unk0x58[0x8];
    Buffer_1407E8A00 t60;                   // 0x60
    char unk0x68[0x8];
    char t70[8];                    // 0x70
    char unk0x78[0x8];
    Buffer_1407E8A00 t80;                   // 0x80
    char unk0x88[0x8];
    Array_1407E8A00 t90;                    // 0x90
    Array_1407E8A00 tA0;                    // 0xA0
    Buffer_1407E8A00 tB0;                   // 0xB0
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x00000001407E8A00
void sub_00000001407E8A00(Object_1407E8A00* pThis)
{
    pThis->pVtbl = g_0000000141755E60;
    pThis->tB0.~Buffer_1407E8A00();
    pThis->tA0.~Array_1407E8A00();
    pThis->t90.~Array_1407E8A00();
    pThis->t80.~Buffer_1407E8A00();
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->t70);
    pThis->t60.~Buffer_1407E8A00();
    pThis->t50.~Ref_1407E8A00();
    pThis->pVtbl = g_00000001417560E8;
    sub_00000001407ECCF0(pThis->t18);
}
