// The Debug build's source for this function (Iblis-2R-Debug 0x1404F9820) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
namespace dbg_1403A13D0 {
extern char g_0000000141DCF310[];   // 0x0000000141DCF310
// iblis: differs the debug build's source gives it this type

static __forceinline void* sub_00000001403A13D0(int nArg1)
{
    return (void*)((long long)g_0000000141DCF310 + (long long)nArg1 * 0x400);
}

}
namespace dbg_14039C750 {
static __forceinline void* sub_00000001403A13D0(int a0) { return (void*)dbg_1403A13D0::sub_00000001403A13D0(a0); }
void* sub_0000000140067470(void*, int, int, int);   // 0x0000000140067470
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_000000014039C750(int nArg1, int nArg2)
{
    int nLocal1 = nArg1 & 0x7F;
    void* pLocal2 = sub_00000001403A13D0(nArg2);
    void* pLocal3 = sub_0000000140067470(pLocal2, nLocal1, nArg1, nArg2);
    return pLocal3;
}

}
namespace dbg_140503BB0 {
static __forceinline void* sub_0000000140503BB0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140506140 {
struct Object_140506140;
struct Object_140506140
{
    char _unk0x00[0x14];
    int n14;                                // 0x14
};

static __forceinline bool sub_0000000140506140(int* pArg1, Object_140506140* pArg2)
{
    return pArg2->n14 == *pArg1;
}

}
namespace dbg_140503E00 {
struct Object_140506140;
struct Object_140506140
{
    char _unk0x00[0x64];
};

static __forceinline void* sub_0000000140503BB0(void* a0) { return (void*)dbg_140503BB0::sub_0000000140503BB0((void*)a0); }
static __forceinline bool sub_0000000140506140(int* a0, Object_140506140* a1) { return dbg_140506140::sub_0000000140506140((int*)a0, (dbg_140506140::Object_140506140*)a1); }

static __forceinline void* sub_0000000140503E00(Object_140506140* pArg1, Object_140506140* pArg2, int nArg3)
{
    for (;;)
    {
        if (pArg1 == pArg2)
            return pArg1;
        if (sub_0000000140506140(&nArg3, pArg1))
            break;
        ++pArg1;
    }
    Object_140506140* pLocal1 = pArg1;
    while ((++pArg1) != pArg2)
    {
        if (!sub_0000000140506140(&nArg3, pArg1))
        {
            *pLocal1 = *(Object_140506140*)sub_0000000140503BB0(pArg1);
            ++pLocal1;
        }
    }
    return pLocal1;
}

}
namespace dbg_140504450 {
static __forceinline void* sub_0000000140504450(int* pArg1, int* pArg2)
{
    *pArg1 = *pArg2;
    return pArg1;
}

}
namespace dbg_140508F00 {
static __forceinline long long sub_0000000140508F00(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140509360 {
struct Object_140508F80;
struct Object_140508F80_1;
struct Object_140508F80_1
{
    Object_140508F80* p00;                  // 0x00
    void* p08;                              // 0x08
};
struct Object_140508F80
{
    char _unk0x00[0x64];
};

static __forceinline void* sub_0000000140509360(Object_140508F80_1* pArg1)
{
    return &pArg1->p00[(long long)pArg1->p08];
}

}
namespace dbg_140502400 {
static __forceinline void sub_0000000140502400(void* pArg1, void* pArg2, unsigned char nArg3)
{
}

}
namespace dbg_140503C60 {
struct Object_140503C60;
struct Object_140503C60_1;
struct Object_140503C60_1
{
    char _unk0x00[0x64];
};
struct Object_140503C60
{
    char _unk0x00[0x64];
};

static __forceinline void* sub_0000000140503C60(Object_140503C60* pArg1, Object_140503C60* pArg2, Object_140503C60_1* pArg3)
{
    long long nLocal1 = pArg2 - pArg1;
    memcpy(pArg3, (const void*)pArg1, nLocal1 * 100);
    return &pArg3[nLocal1];
}

}
namespace dbg_140509470 {
struct Object_140509470;
struct Object_140509470_1;
struct Object_140509470_1
{
    Object_140509470* p00;                  // 0x00
    long long n08;                          // 0x08
};
struct Object_140509470
{
    char _unk0x00[0x64];
};

static __forceinline void sub_0000000140502400(void* a0, void* a1, unsigned char a2) { dbg_140502400::sub_0000000140502400((void*)a0, (void*)a1, (unsigned char)a2); }
static __forceinline void* sub_0000000140503C60(void* a0, void* a1, void* a2) { return (void*)dbg_140503C60::sub_0000000140503C60((dbg_140503C60::Object_140503C60*)a0, (dbg_140503C60::Object_140503C60*)a1, (dbg_140503C60::Object_140503C60_1*)a2); }

static __forceinline void* sub_0000000140509470(Object_140509470_1* pArg1, void* pArg2, void* pArg3)
{
    if (pArg2 == pArg3)
        return pArg3;
    void* pLocal1 = pArg2;
    void* pLocal2 = pArg3;
    Object_140509470* pLocal3 = (Object_140509470*)sub_0000000140503C60(pLocal2, &pArg1->p00[pArg1->n08], pLocal1);
    unsigned char nLocal4;
    sub_0000000140502400(pLocal3, &pArg1->p00[pArg1->n08], nLocal4);
    pArg1->n08 = pLocal3 - pArg1->p00;
    return pLocal1;
}

}
struct Object_1404F9820;
struct Object_140503E00;
struct Object_140509470_1;
#pragma pack(push, 1)
struct Object_1404F9820
{
    char _unk0x00[0x1];
    int n01;                                // 0x01
};
#pragma pack(pop)

extern char g_0000000141D22FB0[];   // 0x0000000141D22FB0
// iblis: differs the debug build's source gives it this type
static __forceinline void* sub_000000014039C750(int a0, int a1) { return (void*)dbg_14039C750::sub_000000014039C750(a0, a1); }
static __forceinline void* sub_0000000140503E00(Object_140503E00* a0, Object_140503E00* a1, int a2) { return (void*)dbg_140503E00::sub_0000000140503E00((dbg_140503E00::Object_140506140*)a0, (dbg_140503E00::Object_140506140*)a1, a2); }
static __forceinline void* sub_0000000140504450(void* a0, void* a1) { return (void*)dbg_140504450::sub_0000000140504450((int*)a0, (int*)a1); }
static __forceinline void* sub_0000000140508F00(void* a0) { return (void*)(unsigned long long)dbg_140508F00::sub_0000000140508F00((char*)a0); }
static __forceinline void* sub_0000000140509360(void* a0) { return (void*)dbg_140509360::sub_0000000140509360((dbg_140509360::Object_140508F80_1*)a0); }
static __forceinline void* sub_0000000140509470(Object_140509470_1* a0, void* a1, void* a2) { return (void*)dbg_140509470::sub_0000000140509470((dbg_140509470::Object_140509470_1*)a0, (void*)a1, (void*)a2); }
struct Unit_1400EE480;
void sub_000000014010FEA0(Unit_1400EE480*);   // 0x000000014010FEA0
static __forceinline void Call_sub_000000014010FEA0(void* a0) { sub_000000014010FEA0((Unit_1400EE480*)a0); }

// 0x00000001400E3DF0
void sub_00000001400E3DF0(Object_1404F9820* pArg1)
{
    Object_1404F9820* pLocal1 = pArg1;
    int nLocal2 = pLocal1->n01;
    void* pLocal3 = sub_000000014039C750(nLocal2, 3);
    if (pLocal3)
    {
        Call_sub_000000014010FEA0(pLocal3);
        return;
    }
    int nLocal4;
    int nLocal5 = *(int*)sub_0000000140504450(&nLocal4, &nLocal2);
    int nLocal6 = nLocal5;
    void* pLocal7 = sub_0000000140509360(g_0000000141D22FB0);
    void* pLocal8 = sub_0000000140508F00(g_0000000141D22FB0);
    void* pLocal9 = sub_0000000140503E00((Object_140503E00*)pLocal8, (Object_140503E00*)pLocal7, nLocal6);
    if (pLocal9 != sub_0000000140509360(g_0000000141D22FB0))
        sub_0000000140509470((Object_140509470_1*)g_0000000141D22FB0, pLocal9, sub_0000000140509360(g_0000000141D22FB0));
}
