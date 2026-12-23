extern char g_000000014171B3F0[];   // 0x000000014171B3F0
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
namespace LinkedVtables { extern void* vt_DerivedSecond_140FBD990[]; }   // 0x00000001417AE598
extern void* g_00000001417AF590[];   // 0x1417AF590

struct Object_140EF7440
{
    void** volatile pVtbl;          // 0x00
    volatile int nField_08;         // 0x08
    volatile int nField_0C;         // 0x0C
    volatile int nField_10;         // 0x10
    void** volatile pVtbl2;         // 0x18
    void* volatile pField_20;       // 0x20
    volatile bool bField_28;        // 0x28
    volatile int nField_2C;         // 0x2C
    volatile int nField_30;         // 0x30
    char pad34[0x1C];               // 0x34..0x4F
    void* volatile pField_50;       // 0x50
    volatile int nField_58;         // 0x58
    char pad5C[4];                  // 0x5C..0x5F
    volatile int nField_60;         // 0x5C..0x77
    char pad64[0x14];
    void* volatile pField_78;       // 0x78
    void* volatile pField_80;       // 0x80
    void* volatile pField_88;       // 0x88
    volatile int nField_90;         // 0x90
};

// 0x140EF7440
Object_140EF7440* sub_000000014140EF7440(Object_140EF7440* pThis)
{
    pThis->nField_08 = 0;
    pThis->nField_0C = 0;
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014171B3F0);
    pThis->pVtbl2 = reinterpret_cast<void**>((char*)g_00000001417320E0);
    pThis->nField_10 = 0;
    pThis->pField_20 = 0;
    pThis->pVtbl = g_00000001417AFCB8;
    pThis->pVtbl2 = vt_DerivedSecond_140FBD990;
    pThis->nField_30 = 0;
    pThis->bField_28 = false;
    pThis->nField_2C = 1;
    pThis->pVtbl = g_00000001417AF590;
    pThis->pVtbl2 = LinkedVtables::vt_DerivedSecond_140FBD990;
    pThis->pField_50 = 0;
    pThis->nField_58 = -1;
    pThis->nField_60 = 0;
    pThis->pField_78 = 0;
    pThis->pField_80 = 0;
    pThis->pField_88 = 0;
    pThis->nField_90 = 0;
    return pThis;
}
