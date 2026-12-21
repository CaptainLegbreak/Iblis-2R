extern void* g_000000014171B3F0[];   // 0x000000014171B3F0
extern void* g_00000001417320E0[];   // 0x00000001417320E0
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* g_00000001417AE598[];   // 0x00000001417AE598
extern void* g_00000001417AE528[];   // 0x00000001417AE528
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

struct Object_140EDE820
{
    void** pVtbl;                   // 0x00
    int n08;                        // 0x08
    int n0C;                        // 0x0C
    int n10;                        // 0x10
    void** pSecondVtbl;             // 0x18
    void* p20;                      // 0x20
    bool b28;                       // 0x28
    int n2C;                        // 0x2C
    int n30;                        // 0x30
    unsigned char pad34[0x50 - 0x34];
    void* p50;                      // 0x50
    int n58;                        // 0x58
    unsigned char pad5C[4];
    int n60;                        // 0x60
    unsigned char pad64[0xB0 - 0x64];
    void* pB0;                      // 0xB0
    void* pB8;                      // 0xB8
    int nC0;                        // 0xC0
    void* pC8;                      // 0xC8
    int nD0;                        // 0xD0
};

// 0x0000000140EDE820
Object_140EDE820* sub_0000000140EDE820(Object_140EDE820* pThis)
{
    pThis->n08 = 0;
    _ReadWriteBarrier();
    pThis->n0C = 0;
    _ReadWriteBarrier();
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014171B3F0);
    pThis->pSecondVtbl = reinterpret_cast<void**>(g_00000001417320E0);
    _ReadWriteBarrier();
    pThis->n10 = 0;
    pThis->p20 = 0;
    _ReadWriteBarrier();
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pSecondVtbl = g_00000001417AE598;
    _ReadWriteBarrier();
    pThis->b28 = false;
    _ReadWriteBarrier();
    pThis->n2C = 1;
    _ReadWriteBarrier();
    pThis->n30 = 0;
    _ReadWriteBarrier();
    pThis->pVtbl = g_00000001417AE528;
    pThis->pSecondVtbl = g_00000001417AE598;
    _ReadWriteBarrier();
    pThis->p50 = 0;
    _ReadWriteBarrier();
    pThis->n58 = -1;
    _ReadWriteBarrier();
    pThis->n60 = 0;
    pThis->pB0 = 0;
    pThis->pB8 = 0;
    pThis->nC0 = 0;
    pThis->pC8 = 0;
    pThis->nD0 = 0;
    return pThis;
}
