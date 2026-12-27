// The Debug build's source for this function (Iblis-2R-Debug 0x145343840) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstdlib>
namespace dbg_14533DB30 {
typedef void (*Fn_14533DB30)(void*, void*);

extern char g_00000001416003A0[];   // 0x00000001416003A0
extern void* g_0000000141E791E0;   // 0x0000000141E791E0
extern Fn_14533DB30 g_0000000141E791E8;   // 0x0000000141E791E8
// iblis: differs the debug build's source gives it this type

static __forceinline void sub_000000014533DB30(void* pArg1)
{
    if ((void*)pArg1 != (void*)g_00000001416003A0)
    {
        if (g_0000000141E791E8)
        {
            g_0000000141E791E8(g_0000000141E791E0, pArg1);
            return;
        }
        free(pArg1);   // 0x00000001414E8158
    }
}

}
namespace dbg_145343FF0 {
struct Object_145343FF0;
struct Object_145343FF0_1;
struct Object_145343FF0_1
{
    int n00;                                // 0x00
    char _unk0x04[0x14];
};
struct Object_145343FF0
{
    Object_145343FF0_1* p00;                // 0x00
    char _unk0x08[0x2C];
    int n34;                                // 0x34
};

extern char g_0000000149CF76E0[];
extern char g_0000000149CF77D8[];
#define _wassert(...) ((void)0)

static __forceinline void* sub_0000000145343FF0(Object_145343FF0* pArg1, int* pArg2)
{
    (void)(pArg1 || (_wassert((const wchar_t*)g_0000000149CF77D8, (const wchar_t*)g_0000000149CF76E0, 787), 0));
    for (int nLocal1 = *pArg2 + 1; nLocal1 < pArg1->n34; ++nLocal1)
    {
        if (pArg1->p00[nLocal1].n00 >= 0)
        {
            *pArg2 = nLocal1;
            return &pArg1->p00[nLocal1];
        }
    }
    return nullptr;
}
#undef _wassert
}
typedef void (*Fn_145343840)(void*);
struct Object_145343840;
struct Object_145343840_1;
struct Object_145343840_1
{
    char _unk0x00[0x8];
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};
struct Object_145343840
{
    void* p00;                              // 0x00
    char _unk0x08[0x18];
    Fn_145343840 p20;                       // 0x20
    Fn_145343840 p28;                       // 0x28
    char _unk0x30[0x19];
    char c49;                               // 0x49
};

static __forceinline void sub_000000014533DB30(void* a0) { dbg_14533DB30::sub_000000014533DB30((void*)a0); }
static __forceinline void* sub_0000000145343FF0(void* a0, void* a1) { return (void*)dbg_145343FF0::sub_0000000145343FF0((dbg_145343FF0::Object_145343FF0*)a0, (int*)a1); }

// 0x00000001413A62F0
void sub_00000001413A62F0(void* pArg1)
{
    if (!pArg1)
        return;
    if (((Object_145343840*)pArg1)->p00)
    {
        if (((Object_145343840*)pArg1)->p20 || ((Object_145343840*)pArg1)->p28)
        {
            int nLocal1 = -1;
            Object_145343840_1* pLocal2;
            while (pLocal2 = (Object_145343840_1*)sub_0000000145343FF0(pArg1, &nLocal1))
            {
                if (((Object_145343840*)pArg1)->p20 && pLocal2->p10)
                    ((Object_145343840*)pArg1)->p20(pLocal2->p10);
                if (((Object_145343840*)pArg1)->p28 && pLocal2->p08)
                    ((Object_145343840*)pArg1)->p28(pLocal2->p08);
            }
        }
        sub_000000014533DB30(((Object_145343840*)pArg1)->p00);
        ((Object_145343840*)pArg1)->p00 = nullptr;
    }
    if (((Object_145343840*)pArg1)->c49)
        sub_000000014533DB30(pArg1);
}
