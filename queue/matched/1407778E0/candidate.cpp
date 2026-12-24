extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
struct Counted_140775010;
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd);   // 0x0000000140775010
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
void sub_000000014077BBD0(void* pMember);   // 0x000000014077BBD0
extern const char g_0000000141668D00[];   // 0x0000000141668D00
extern const char g_0000000141668FC0[];   // 0x0000000141668FC0

inline void Free_1407778E0(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Buffer_1407778E0
{
    void* p;
    ~Buffer_1407778E0()
    {
        if (p)
        {
            Free_1407778E0(p);
            p = 0;
        }
    }
};

struct Shared_1407778E0
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
struct Ref_1407778E0
{
    Shared_1407778E0* p;
    ~Ref_1407778E0()
    {
        Shared_1407778E0* pShared = p;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy(0);
            Free_1407778E0(pShared);
        }
    }
};

struct Array_1407778E0
{
    void* p;
    int n;
    ~Array_1407778E0()
    {
        if (p)
        {
            sub_0000000140775010((Counted_140775010**)p, 0, n);
            if (p)
            {
                Free_1407778E0(p);
                p = 0;
            }
        }
    }
};

struct Object_1407778E0
{
    const void* pVtbl;                      // 0x00
    char unk0x08[0x10];
    char t18[8];                    // 0x18
    char unk0x20[0x30];
    Ref_1407778E0 t50;                      // 0x50
    char unk0x58[0x8];
    Buffer_1407778E0 t60;                   // 0x60
    char unk0x68[0x8];
    char t70[8];                    // 0x70
    char unk0x78[0x8];
    Buffer_1407778E0 t80;                   // 0x80
    char unk0x88[0x8];
    Array_1407778E0 t90;                    // 0x90
    Array_1407778E0 tA0;                    // 0xA0
    Buffer_1407778E0 tB0;                   // 0xB0
};

// Destructor: frees the buffers and drops the references from the last member to the first, then runs the base's.
// 0x00000001407778E0
void sub_00000001407778E0(Object_1407778E0* pThis)
{
    pThis->pVtbl = g_0000000141668D00;
    pThis->tB0.~Buffer_1407778E0();
    pThis->tA0.~Array_1407778E0();
    pThis->t90.~Array_1407778E0();
    pThis->t80.~Buffer_1407778E0();
    sub_0000000140778900((RefArray_140778900*)pThis->t70);
    pThis->t60.~Buffer_1407778E0();
    pThis->t50.~Ref_1407778E0();
    pThis->pVtbl = g_0000000141668FC0;
    sub_000000014077BBD0(pThis->t18);
}
