// The Debug build's source for this function (Iblis-2R-Debug 0x145342470) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143435860 {
void* sub_0000000140A836D0(void* pArg1, void* pArg2, int nFlags, void* pArg4, void* pArg5, void* pArg6);   // 0x0000000140A836D0

static __forceinline void* sub_0000000143435860(void* pArg1, void* pArg4, void* pArg5, void* pArg6)
{
    return sub_0000000140A836D0(pArg1, nullptr, 0x110000, pArg4, pArg5, pArg6);
}

}
struct Object_145342470;
struct Object_145342470_1;
struct Object_145342470
{
    int n00;                            // 0x00
};
struct Object_145342470_1
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
};

extern unsigned short* g_000000014160A620[1];   // 0x000000014160A620
static __forceinline void* sub_0000000143435860(void* a0, void* a1, void* a2, void* a3) { return (void*)dbg_143435860::sub_0000000143435860((void*)a0, (void*)a1, (void*)a2, (void*)a3); }
struct D2Callback140A5E770Strc;
bool sub_0000000140A5E770(D2Callback140A5E770Strc* pCallback);   // 0x0000000140A5E770

// 0x00000001413A59B0
void sub_00000001413A59B0(Object_145342470_1* pArg1, Object_145342470* pArg2)
{
    if (pArg2->n00 > 0)
    {
        return;
    }
    sub_0000000143435860(g_000000014160A620, 0, (void*)sub_0000000140A5E770, pArg1);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 9);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 10);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 14);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 28);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 32);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 133);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 134);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 127);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0x200A);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0x2010);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0x206A);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0x2070);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xFEFF);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xFF00);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 160);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 161);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0x2007);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0x2008);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0x202F);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0x2030);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 97);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 123);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 65);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 91);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xFF41);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xFF5B);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xFF21);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xFF3B);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 103);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 71);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xFF47);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xFF27);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0x2060);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xFFF0);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xFFFC);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xE0000);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 0xE1000);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 847);
    ((void (*)(void*, int))pArg1->p08)(pArg1->p00, 848);
}
