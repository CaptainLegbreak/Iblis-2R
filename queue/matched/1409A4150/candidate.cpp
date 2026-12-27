// The Debug build's source for this function (Iblis-2R-Debug 0x1432C4F10) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14093D850 {
static __forceinline void sub_000000014093D850(void* pArg1)
{
}

}
namespace dbg_143795470 {
extern "C" __declspec(dllimport) void InitializeCriticalSection(void*);

static __forceinline unsigned char sub_0000000143795470(void* pArg1)
{
    void* pLocal1 = pArg1;
    InitializeCriticalSection(pLocal1);
    return 1;
}

}
struct Object_1432C4F10;
struct Object_1432C4F10
{
    void* p00;                              // 0x00
    unsigned char n08;                      // 0x08
    char _unk0x09[0x27];
    void* p30;                              // 0x30
    unsigned char n38;                      // 0x38
    char _unk0x39[0x7];
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    int n80;                                // 0x80
    int n84;                                // 0x84
    int n88;                                // 0x88
    char _unk0x8C[0x4];
    void* p90;                              // 0x90
    void* p98;                              // 0x98
    void* pA0;                              // 0xA0
    void* pA8;                              // 0xA8
    int nB0;                                // 0xB0
    int nB4;                                // 0xB4
    int nB8;                                // 0xB8
};

extern void* g_0000000141675EB8[];   // 0x0000000141675EB8
static __forceinline void sub_000000014093D850(void* a0) { dbg_14093D850::sub_000000014093D850((void*)a0); }
static __forceinline bool sub_0000000143795470(void* a0) { return (bool)dbg_143795470::sub_0000000143795470((void*)a0); }

// 0x00000001409A4150
void* sub_00000001409A4150(Object_1432C4F10* pArg1, void* pArg2, void* pArg3)
{
    pArg1->p00 = ((char*)g_0000000141675EB8);
    pArg1->p30 = pArg2;
    pArg1->n38 = 0;

    pArg1->p48 = nullptr;
    pArg1->p50 = nullptr;
    pArg1->p58 = nullptr;
    pArg1->p60 = nullptr;
    pArg1->p68 = nullptr;
    pArg1->p70 = nullptr;
    pArg1->p78 = nullptr;
    pArg1->n80 = 0x10000;
    pArg1->n84 = 64;
    pArg1->n88 = -1;
    pArg1->p90 = nullptr;
    pArg1->p98 = nullptr;
    pArg1->pA0 = nullptr;
    pArg1->pA8 = nullptr;
    pArg1->nB0 = 0;
    pArg1->nB4 = 0;
    pArg1->nB8 = 0;
    sub_0000000143795470(&pArg1->n08);
    return pArg1;
}
