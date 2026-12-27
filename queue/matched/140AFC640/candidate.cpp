// The Debug build's source for this function (Iblis-2R-Debug 0x143673EC0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1436A8790 {
struct Object_1436A8790;
struct Object_1436A8790
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
};

static __forceinline void sub_00000001436A8790(Object_1436A8790* pArg1, void* pArg2)
{
    pArg1->p18 = 0;
    pArg1->p10 = pArg2;
    pArg1->p00 = 0;
    pArg1->p08 = 0;
}

}
namespace dbg_1436A9390 {
typedef void (*Fn_1436A9390)(void*);
struct Object_1436A9390;
struct Object_1436A9390_1;
struct Object_1436A9390_1
{
    char _unk0x00[0x18];
    void* p18;                              // 0x18
    void* p20;                              // 0x20
};
struct Object_1436A9390
{
    char _unk0x00[0x18];
    Fn_1436A9390 p18;                       // 0x18
};

extern Fn_1436A9390 gpfn_00000001418A86E8;   // 0x00000001418A86E8
// iblis: differs the debug build's source gives it this type

static __forceinline void sub_00000001436A9390(Object_1436A9390* pArg1, Object_1436A9390_1* pArg2)
{
    Object_1436A9390* pLocal1 = pArg1;
    Object_1436A9390_1* pLocal2 = pArg2;
    if (pLocal2->p18)
    {
        pLocal1->p18(pLocal2->p18);
        pLocal2->p18 = nullptr;
    }
    pLocal2->p20 = nullptr;
    gpfn_00000001418A86E8(pLocal2);
}

}
namespace dbg_1436A8BC0 {
typedef void* (*Fn_1436A8BC0)(void*);
struct Object_1436A8BC0;
struct Object_1436A8BC0_1;
struct sub_00000001436AA830_Object;
struct Object_1436A8BC0_1
{
    char _unk0x00[0x20];
};
struct Object_1436A8BC0
{
    Object_1436A8BC0_1* p00;                // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
    char _unk0x24[0x4];
    void* p28;                              // 0x28
};

extern Fn_1436A8BC0 gpfn_00000001418A8548;   // 0x00000001418A8548
// iblis: differs the debug build's source gives it this type
static __forceinline void sub_00000001436A8790(void* a0, void* a1) { dbg_1436A8790::sub_00000001436A8790((dbg_1436A8790::Object_1436A8790*)a0, (void*)a1); }
static __forceinline void sub_00000001436A9390(void* a0, void* a1) { dbg_1436A9390::sub_00000001436A9390((dbg_1436A9390::Object_1436A9390*)a0, (dbg_1436A9390::Object_1436A9390_1*)a1); }

static __forceinline int sub_00000001436A8BC0(void* pArg1, int nArg2, void* pArg3, void* pArg4, void* pArg5)
{
    if (nArg2 == 0 || !pArg3 || !pArg4 || !pArg5)
        return 1;
    ((Object_1436A8BC0*)pArg1)->p08 = pArg3;
    ((Object_1436A8BC0*)pArg1)->p10 = pArg4;
    ((Object_1436A8BC0*)pArg1)->p18 = pArg5;
    ((Object_1436A8BC0*)pArg1)->p28 = nullptr;
    ((Object_1436A8BC0*)pArg1)->n20 = nArg2;
    ((Object_1436A8BC0*)pArg1)->p00 = (Object_1436A8BC0_1*)gpfn_00000001418A8548((void*)((long long)nArg2 * 32));
    if (((Object_1436A8BC0*)pArg1)->p00)
    {
        for (int nLocal1 = 0; nLocal1 < nArg2; ++nLocal1)
        {
            sub_00000001436A8790(&((Object_1436A8BC0*)pArg1)->p00[nLocal1], (void*)sub_00000001436A9390);
        }
        return 0;
    }
    ((Object_1436A8BC0*)pArg1)->n20 = 0;
    return 1;
}

}
typedef void* (*Fn_143673EC0)(int, int);
typedef void (*Fn_143673EC0_1)(void*);
struct HashTable_140AFC570;
struct Object_143673EC0;
struct sub_00000001436AA830_Object;
struct Object_143673EC0
{
    unsigned char n00;                      // 0x00
};

extern Fn_143673EC0_1 gpfn_00000001418A86E8;   // 0x00000001418A86E8
// iblis: differs the debug build's source gives it this type
extern Fn_143673EC0 g_00000001418A92D8;   // 0x00000001418A92D8
// iblis: differs the debug build's source gives it this type
void* sub_0000000140AFC570(HashTable_140AFC570*, long long);   // 0x0000000140AFC570
unsigned __int64 sub_0000000140AFC620(unsigned __int64* pKey, void* pUnused, unsigned __int64 nBuckets);   // 0x0000000140AFC620
int sub_0000000140AFC630(__int64* pLeft, void* pUnused, __int64* pRight);   // 0x0000000140AFC630
void sub_0000000140063C80();   // 0x0000000140063C80
static __forceinline int sub_00000001436A8BC0(void* a0, int a1, unsigned long long(*a2)(void const*,unsigned long long), int(*a3)(void const*,unsigned long long,void const*,unsigned long long), void(*a4)(sub_00000001436AA830_Object*)) { return dbg_1436A8BC0::sub_00000001436A8BC0((void*)a0, a1, (void*)a2, (void*)a3, (void*)a4); }
void* sub_0000000140B19C60(void*, void*, void*, void*);   // 0x0000000140B19C60
void sub_0000000140B19E60(void*);   // 0x0000000140B19E60

// 0x0000000140AFC640
void* sub_0000000140AFC640(HashTable_140AFC570* pArg1, void* pArg2)
{
    void* pLocal1 = sub_0000000140AFC570(pArg1, (long long)pArg2);
    if (pLocal1)
        return pLocal1;
    Object_143673EC0* pLocal2 = (Object_143673EC0*)g_00000001418A92D8(1, 72);
    if (!pLocal2)
        return nullptr;
    if (sub_00000001436A8BC0(&pLocal2->n00, 13, (unsigned long long(*)(void const*,unsigned long long))sub_0000000140AFC620, (int(*)(void const*,unsigned long long,void const*,unsigned long long))sub_0000000140AFC630, (void(*)(sub_00000001436AA830_Object*))sub_0000000140063C80))
    {
        gpfn_00000001418A86E8(pLocal2);
        return nullptr;
    }
    if (!sub_0000000140B19C60(pArg1, &pArg2, (void*)8, pLocal2))
    {
        sub_0000000140B19E60(&pLocal2->n00);
        gpfn_00000001418A86E8(pLocal2);
        return nullptr;
    }
    return pLocal2;
}
