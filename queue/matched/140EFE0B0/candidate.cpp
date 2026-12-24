extern char g_000000014162FB10[];   // 0x000000014162FB10
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
extern void* g_00000001416C5DD8[];   // 0x00000001416C5DD8
namespace LinkedVtables { extern void* vt_DerivedSecond_140F396C0[]; }   // 0x00000001416C0F58

struct Object_140EFE0B0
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
    void* _unk38[3];                // 0x38
    void* volatile pField_50;                // 0x50
    volatile int nField_58;                  // 0x58
    void* volatile pField_60;                // 0x60
    void* _unk68;                   // 0x68
    void* volatile pField_70;                // 0x70
    volatile float fField_78;                // 0x78
    void* volatile pField_80;                // 0x80
    volatile bool bField_88;                 // 0x88
};

// 0x0000000140EFE0B0
Object_140EFE0B0* sub_0000000140EFE0B0(Object_140EFE0B0* pThis)
{
    pThis->nField_08 = 0;
    pThis->nField_0C = 0;
    pThis->pVtbl = reinterpret_cast<void**>(g_000000014162FB10);
    pThis->pVtbl2 = reinterpret_cast<void**>((char*)g_0000000141645A60);
    pThis->nField_10 = 0;
    pThis->pField_20 = 0;
    pThis->pVtbl = g_00000001416C26B8;
    pThis->pVtbl2 = vt_DerivedSecond_140F396C0;
    pThis->nField_30 = 0;
    pThis->bField_28 = false;
    pThis->nField_2C = 1;
    pThis->pVtbl = g_00000001416C5DD8;
    pThis->pVtbl2 = LinkedVtables::vt_DerivedSecond_140F396C0;
    pThis->pField_50 = 0;
    pThis->nField_58 = -1;
    pThis->pField_60 = 0;
    pThis->pField_70 = 0;
    pThis->fField_78 = 1.0f;
    pThis->pField_80 = 0;
    pThis->bField_88 = false;
    return pThis;
}
