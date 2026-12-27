// The Debug build's source for this function (Iblis-2R-Debug 0x143674120) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include <cstdarg>
namespace dbg_143672B20 {
struct Link_140B19870;
struct List_140B19870;
struct Object_143672B20;
struct Object_143672B20_1;
struct Object_143672B20_1
{
    char _unk0x00[0x18];
    Object_143672B20* p18;                  // 0x18
    char _unk0x20[0x18];
    unsigned char n38;                      // 0x38
};
struct Object_143672B20
{
    char _unk0x00[0x478];
    unsigned char n478;                     // 0x478
};

void sub_0000000140B19870(List_140B19870*, Link_140B19870*, void*);   // 0x0000000140B19870

static __forceinline void sub_0000000143672B20(Object_143672B20_1* pArg1)
{
    Object_143672B20* pLocal1 = pArg1->p18;
    if (pLocal1)
        sub_0000000140B19870((List_140B19870*)(&pLocal1->n478), (Link_140B19870*)(&pArg1->n38), nullptr);
    pArg1->p18 = nullptr;
}

}
namespace dbg_143673C40 {
struct Link_140B19870;
struct List_140B19870;
struct Object_1436724A0_1;
struct Object_143673C40;
struct Object_143673C40_1;
struct Object_143673C40_2;
struct Object_143673C40
{
    char _unk0x00[0x40];
    void* p40;                          // 0x40
};
struct Object_143673C40_1
{
    void* p00;                          // 0x00
};
struct Object_143673C40_2
{
    char _unk0x00[0x127E];
    unsigned char n127E;                // 0x127E
};

void sub_0000000140B00530(void*, void*, int);   // 0x0000000140B00530
struct Obj_140B18D80;
void sub_0000000140B18D80(Obj_140B18D80*);   // 0x0000000140B18D80
struct Obj_140B18D80 { char pad[0x50]; int n50; };
static __forceinline void Call_sub_0000000140B18D80(void* a0, int a1) { Obj_140B18D80* p = (Obj_140B18D80*)a0; if (p->n50 != a1) { p->n50 = a1; sub_0000000140B18D80(p); } }
void sub_0000000140B19870(List_140B19870*, Link_140B19870*, void*);   // 0x0000000140B19870

static __forceinline void sub_0000000143673C40(Object_143673C40* pArg1)
{
    Object_143673C40_1* pLocal1 = (Object_143673C40_1*)pArg1->p40;
    if (pLocal1)
    {
        Object_143673C40_2* pLocal2 = (Object_143673C40_2*)pLocal1->p00;
        do
        {
        } while (false);
        Call_sub_0000000140B18D80(pLocal2, 2);
        sub_0000000140B19870((List_140B19870*)(&pArg1->p40), (Link_140B19870*)pLocal1, 0);
        sub_0000000140B00530(pLocal2, nullptr, 8);
        pLocal2->n127E = 1;
    }
}

}
namespace dbg_14367D610 {
struct Object_14367D610;
struct Object_14367D610
{
    char _unk0x00[0xE38];
    unsigned char nE38;                     // 0xE38
};

void sub_0000000140B13A50(void*);   // 0x0000000140B13A50

static __forceinline void sub_000000014367D610(Object_14367D610* pArg1)
{
    sub_0000000140B13A50(&pArg1->nE38);
}

}
namespace dbg_1436A2080 {
typedef void (*Fn_1436A2080)(void*, int, int, void*);
struct Object_1436A2080;
struct Object_1436A2080_1;
struct Object_1436A2080_1
{
    char _unk0x00[0xE8];
    Object_1436A2080* pE8;                  // 0xE8
};
struct Object_1436A2080
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
    char _unk0x08[0x8];
    Fn_1436A2080 p10;                       // 0x10
    char _unk0x18[0x8];
    void* p20;                              // 0x20
};

static __forceinline int sub_00000001436A2080(Object_1436A2080_1* pArg1, int nArg2, int nArg3)
{
    Object_1436A2080* pLocal1 = pArg1->pE8;
    if (!pLocal1)
        return 3;
    if (pLocal1->n04 & 1 << nArg2 && pLocal1->p10)
        pLocal1->p10(pArg1, nArg2, nArg3, pLocal1->p20);
    return 0;
}

}
namespace dbg_1436A2110 {
typedef void (*Fn_1436A2110)(void*, int, void*);
struct Object_1436A2110;
struct Object_1436A2110_1;
struct Object_1436A2110_1
{
    char _unk0x00[0xE8];
    Object_1436A2110* pE8;                  // 0xE8
};
struct Object_1436A2110
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
    char _unk0x08[0x10];
    Fn_1436A2110 p18;                       // 0x18
    void* p20;                              // 0x20
};

static __forceinline int sub_00000001436A2110(Object_1436A2110_1* pArg1, int nArg2)
{
    Object_1436A2110* pLocal1 = pArg1->pE8;
    if (!pLocal1)
        return 3;
    if (pLocal1->n04 & 1 << nArg2 && pLocal1->p18)
        pLocal1->p18(pArg1, nArg2, pLocal1->p20);
    return 0;
}

}
namespace dbg_1436A8500 {
struct Object_1436A8500;
struct Object_1436A8500
{
    long long n00;                          // 0x00
    int n08;                                // 0x08
    char _unk0x0C[0x4];
};

extern bool g_0000000142533680;   // 0x0000000142533680
extern long long g_0000000142533678;   // 0x0000000142533678
extern "C" __declspec(dllimport) int GetTickCount();
extern "C" __declspec(dllimport) void QueryPerformanceCounter(void*);

static __forceinline void* sub_00000001436A8500(Object_1436A8500* pArg1)
{
    Object_1436A8500 tLocal1;
    if ((*(unsigned char*)&g_0000000142533680))
    {
        long long nLocal2;
        QueryPerformanceCounter(&nLocal2);
        tLocal1.n00 = nLocal2 / g_0000000142533678;
        tLocal1.n08 = (int)(nLocal2 % g_0000000142533678 * 0xF4240 / g_0000000142533678);
    }
    else
    {
        unsigned int nLocal3 = GetTickCount();
        unsigned int nS = nLocal3 / 1000; tLocal1.n00 = nS; tLocal1.n08 = (nLocal3 - nS * 1000) * 1000;
    }
    *pArg1 = tLocal1;
    return pArg1;
}

}
namespace dbg_143697AF0 {
struct Object_143697AF0;
struct Object_143697AF0_1;
struct Object_143697AF0
{
    char _unk0x00[0x84];
    int n84;                            // 0x84
};
struct Object_143697AF0_1
{
    char _unk0x00[0x3A9];
    unsigned char n3A9;                 // 0x3A9
    char _unk0x3AA[0x3E];
    Object_143697AF0* p3E8;             // 0x3E8
};

static __forceinline void sub_0000000143697AF0(Object_143697AF0_1* pArg1, int nArg2)
{
    do
    {
    } while (false);
    unsigned char nLocal1 = (nArg2 == 1 || (nArg2 == 2 && !(pArg1->p3E8->n84 & 512))) == false ? 0 : 1;
    if (nArg2 == 2 && pArg1->p3E8->n84 & 512)
    {
        return;
    }
    if (nLocal1 != pArg1->n3A9)
    {
        pArg1->n3A9 = nLocal1;
    }
}

}
namespace dbg_1436BF8C0 {
extern "C" __declspec(dllimport) int CloseHandle(void*);

static __forceinline void sub_00000001436BF8C0(void* pArg1)
{
    CloseHandle(pArg1);
}

}
namespace dbg_1436BF8E0 {
extern "C" __declspec(dllimport) int __stdcall WaitForSingleObjectEx(void*, unsigned long, int);
struct Object_1436BF8E0;
struct Object_1436BF8E0
{
    void* p00;                          // 0x00
};

static __forceinline void sub_00000001436BF8C0(void* a0) { dbg_1436BF8C0::sub_00000001436BF8C0((void*)a0); }

static __forceinline int sub_00000001436BF8E0(Object_1436BF8E0* pArg1)
{
    int nLocal1 = !WaitForSingleObjectEx(pArg1->p00, 0xFFFFFFFF, 0);
    sub_00000001436BF8C0(pArg1->p00);
    pArg1->p00 = 0;
    return nLocal1;
}

}
namespace dbg_14367D640 {
struct Object_14367D640;
struct Object_14367D640
{
    char _unk0x00[0xE48];
    void** pE48;                            // 0xE48
    char _unk0xE50[0x10];
    unsigned char nE60;                     // 0xE60
};

static __forceinline void sub_000000014367D610(void* a0) { dbg_14367D610::sub_000000014367D610((dbg_14367D610::Object_14367D610*)a0); }

static __forceinline void sub_000000014367D640(Object_14367D640* pArg1)
{
    void** pLocal1 = pArg1->pE48;
    if (pLocal1 && *pLocal1)
    {
        dbg_1436BF8E0::sub_00000001436BF8E0((dbg_1436BF8E0::Object_1436BF8E0*)pLocal1);
        pArg1->nE60 = 1;
    }
    sub_000000014367D610(pArg1);
}

}
namespace dbg_14367E850 {
struct Object_14367E850;
struct Object_14367E850
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};

extern char gpfn_00000001418A86E8[];   // 0x00000001418A86E8
// iblis: differs the debug build's source gives it this type

static __forceinline void sub_000000014367E850(Object_14367E850* pArg1)
{
    do
    {
    } while (false);
    do
    {
        ((void (*)(void*))((void*)(*(long long*)gpfn_00000001418A86E8)))(pArg1->p00);
        pArg1->p00 = 0;
    } while (false);
    pArg1->p10 = 0;
    pArg1->p08 = 0;
}

}
namespace dbg_143684000 {
struct Object_143684690_1;
struct Object_143689AC0;
struct Object_1436A8500;
struct Object_143684000;
struct Object_143684000_1;
struct Object_143684000_2;
struct Object_143684000_3;
struct Object_143684000_4;
struct Object_143684000
{
    char _unk0x00[0x18];
    int n18;                            // 0x18
    char _unk0x1C[0x124];
    int n140;                           // 0x140
};
struct Object_143684000_1
{
    char _unk0x00[0xD8];
    Object_143684000* pD8;              // 0xD8
};
struct Object_143684000_2
{
    long long _unk0x00[2];
};
struct Object_143684000_3
{
    void* _unk0x00[2];
};
struct Object_143684000_4
{
    char _unk0x00[0x1E0];
    unsigned char n1E0;                 // 0x1E0
};

extern char g_0000000141695458[];   // 0x0000000141695458
struct Owner_140B151B0;
void* sub_0000000140B151B0(Owner_140B151B0*);   // 0x0000000140B151B0
static __forceinline void* Call_sub_0000000140B151B0(void* a0) { return (void*)sub_0000000140B151B0((Owner_140B151B0*)a0); }
void* sub_0000000140B159D0(Object_143684690_1*);   // 0x0000000140B159D0
int sub_0000000140B0C370(void*, Object_143689AC0*, unsigned char);   // 0x0000000140B0C370
void sub_0000000140B06A00(void*, void*, ...);   // 0x0000000140B06A00
static __forceinline void* sub_00000001436A8500(Object_1436A8500* a0) { return (void*)dbg_1436A8500::sub_00000001436A8500((dbg_1436A8500::Object_1436A8500*)a0); }

static __forceinline bool sub_0000000143684000(Object_143684000_1* pArg1, Object_143684000_4* pArg2)
{
    unsigned long long nLocal1 = (long long)(pArg1->pD8->n140 < 0 ? pArg1->pD8->n18 << 2 : pArg1->pD8->n140);
    void* pLocal2 = 0;
    Object_143684000_3 tLocal3;
    *(Object_143684000_2*)(&pArg2->n1E0) = *(Object_143684000_2*)sub_00000001436A8500((Object_1436A8500*)(&tLocal3));
    if (nLocal1 > 0 && Call_sub_0000000140B151B0(pArg1) > (void*)nLocal1)
    {
        sub_0000000140B06A00(pArg1, g_0000000141695458);
        pLocal2 = sub_0000000140B159D0((Object_143684690_1*)pArg1);
        if (pLocal2)
        {
            sub_0000000140B0C370(pArg1, (Object_143689AC0*)pLocal2, 0);
        }
    }
    return !(pLocal2 == pArg2 ? 0 : 1) ? 0 : 1;
}

}
namespace dbg_1436B6F90 {
struct Object_1436B6F90;
struct Object_1436B6F90
{
    char _unk0x00[0x1D8];
    void* p1D8;                             // 0x1D8
    char _unk0x1E0[0x958];
    void* pB38;                             // 0xB38
    char _unk0xB40[0x2C];
    int nB6C;                               // 0xB6C
    char _unk0xB70[0x148];
    int nCB8;                               // 0xCB8
    unsigned char nCBC;                     // 0xCBC
};

extern char g_0000000141633AF8[];   // 0x0000000141633AF8
int sub_0000000140B1C8D0(void*, void*, ...);   // 0x0000000140B1C8D0
// iblis: differs the debug build's source gives it this prototype
int sub_0000000140B1F2B0(void*);   // 0x0000000140B1F2B0

static __forceinline int sub_00000001436B6F90(Object_1436B6F90* pArg1)
{
    pArg1->pB38 = nullptr;
    int nLocal1 = sub_0000000140B1F2B0(pArg1);
    if (nLocal1 != 0)
        return nLocal1;
    if (!(pArg1->nB6C & 0x10) && !pArg1->nCBC)
        sub_0000000140B1C8D0(pArg1->p1D8, g_0000000141633AF8);
    pArg1->nCB8 = 0;
    return 0;
}

}
typedef void (*Fn_143674120)(void*);
typedef int (*Fn_143674120_1)(void*, int, bool);
struct Object_143674120;
struct Object_143674120_1;
struct Object_143674120_2;
struct Object_1436842C0_1;
struct Object_1436842C0_3;
struct Object_143689AC0;
struct Object_143674120_2
{
    char _unk0x00[0x100];
};
struct Object_143674120_1
{
    char _unk0x00[0x28];
};
struct Object_143674120
{
    char _unk0x00[0x18];
    Fn_143674120_1 p18;                     // 0x18
    char _unk0x20[0x64];
    int n84;                                // 0x84
};
struct Object_1436842C0_3
{
    char _unk0x00[0x18];
    Object_1436842C0_1* p18;                // 0x18
    char _unk0x20[0xB8];
    void* pD8;                              // 0xD8
    char _unk0xE0[0x8];
    void* pE8;                              // 0xE8
    char _unk0xF0[0xA8];
    void* p198;                             // 0x198
    void* p1A0;                             // 0x1A0
    char _unk0x1A8[0x93B];
    unsigned char nAE3;                     // 0xAE3
    char _unk0xAE4[0x1FC];
    int nCE0;                               // 0xCE0
    char _unk0xCE4[0x24];
    void* pD08;                             // 0xD08
    void* pD10;                             // 0xD10
    char _unk0xD18[0x28];
    Object_143674120_1 atD40[1];            // 0xD40
    char _unk0xD68[0x50];
    unsigned int nDB8;                      // 0xDB8
    char _unk0xDBC[0x4C0];
    unsigned char n127C;                    // 0x127C
};
struct Object_1436842C0_1
{
    Object_1436842C0_3* p00;                // 0x00
    char _unk0x08[0x60];
    int n68;                                // 0x68
    char _unk0x6C[0x4];
    void* p70;                              // 0x70
    char _unk0x78[0x38];
    void* pB0;                              // 0xB0
    char _unk0xB8[0x28];
    void* pE0;                              // 0xE0
    char _unk0xE8[0x18];
    void* p100;                             // 0x100
    char _unk0x108[0x30];
    void* p138;                             // 0x138
    char _unk0x140[0x264];
    unsigned char n3A4;                     // 0x3A4
    unsigned char n3A5;                     // 0x3A5
    char _unk0x3A6[0x3];
    unsigned char n3A9;                     // 0x3A9
    char _unk0x3AA[0x2];
    unsigned char n3AC;                     // 0x3AC
    char _unk0x3AD[0x3B];
    Object_143674120* p3E8;                 // 0x3E8
    char _unk0x3F0[0x88];
    Object_1436842C0_3** p478;              // 0x478
    char _unk0x480[0x10];
    void* p490;                             // 0x490
    char _unk0x498[0x18];
    int n4B0;                               // 0x4B0
    int n4B4;                               // 0x4B4
    char _unk0x4B8[0xF0];
    int n5A8;                               // 0x5A8
    int n5AC;                               // 0x5AC
};

extern Fn_143674120 gpfn_00000001418A86E8;   // 0x00000001418A86E8
// iblis: differs the debug build's source gives it this type
extern char g_0000000141692228[];   // 0x0000000141692228
extern char g_0000000141637154[];   // 0x0000000141637154
static __forceinline void sub_0000000143672B20(void* a0) { dbg_143672B20::sub_0000000143672B20((dbg_143672B20::Object_143672B20_1*)a0); }
static __forceinline void sub_0000000143673C40(void* a0) { dbg_143673C40::sub_0000000143673C40((dbg_143673C40::Object_143673C40*)a0); }
static __forceinline int sub_000000014367D640(void* a0) { dbg_14367D640::sub_000000014367D640((dbg_14367D640::Object_14367D640*)a0); return (int)0; }
static __forceinline void sub_000000014367E850(void* a0) { dbg_14367E850::sub_000000014367E850((dbg_14367E850::Object_14367E850*)a0); }
static __forceinline bool sub_0000000143684000(void* a0, void* a1) { return dbg_143684000::sub_0000000143684000((dbg_143684000::Object_143684000_1*)a0, (dbg_143684000::Object_143684000_4*)a1); }
int sub_0000000140B15580(Object_1436842C0_3*, Object_1436842C0_1*, unsigned char);   // 0x0000000140B15580
int sub_0000000140B0C370(void*, Object_143689AC0*, unsigned char);   // 0x0000000140B0C370
int sub_0000000140B0E090(void*);   // 0x0000000140B0E090
// iblis: differs the debug build's source gives it this prototype
void sub_0000000140B06A00(void*, void*, ...);   // 0x0000000140B06A00
static __forceinline void sub_0000000143697AF0(void* a0, int a1) { dbg_143697AF0::sub_0000000143697AF0((dbg_143697AF0::Object_143697AF0_1*)a0, a1); }
int sub_0000000140B1C750(char*, unsigned long long, char const*, ...);   // 0x0000000140B1C750
static __forceinline int sub_00000001436A2080(void* a0, int a1, int a2) { return dbg_1436A2080::sub_00000001436A2080((dbg_1436A2080::Object_1436A2080_1*)a0, a1, a2); }
static __forceinline int sub_00000001436A2110(void* a0, int a1) { return dbg_1436A2110::sub_00000001436A2110((dbg_1436A2110::Object_1436A2110_1*)a0, a1); }
int sub_0000000140B1D540(void*, void*);   // 0x0000000140B1D540
void sub_0000000140B1C900(void*);   // 0x0000000140B1C900
static __forceinline int sub_00000001436B6F90(void* a0) { return dbg_1436B6F90::sub_00000001436B6F90((dbg_1436B6F90::Object_1436B6F90*)a0); }

// 0x0000000140AFCD40
int sub_0000000140AFCD40(Object_1436842C0_3* pArg1, int nArg2, unsigned char nArg3)
{
    Object_1436842C0_1* pLocal1 = pArg1->p18;
    do
    {
    } while (0);
    if (pArg1->n127C)
        return 0;
    pLocal1->p00 = pArg1;
    sub_000000014367D640(pArg1);
    do
    {
        gpfn_00000001418A86E8(pArg1->p1A0);
        pArg1->p1A0 = nullptr;
    } while (0);
    do
    {
        gpfn_00000001418A86E8(pArg1->p198);
        pArg1->p198 = nullptr;
    } while (0);
    switch (nArg2)
    {
    case 23:
    case 26:
    case 42:
        nArg3 = 1;
    }
    int nLocal2;
    if (pLocal1->p3E8->p18)
        nLocal2 = pLocal1->p3E8->p18(pArg1, nArg2, *(bool*)&nArg3);
    else
        nLocal2 = nArg2;
    if (nLocal2 != 42)
    {
        int nLocal3 = sub_00000001436B6F90(pArg1);
        if (nLocal2 == 0 && nLocal3 != 0)
            nLocal2 = 42;
    }
    sub_0000000143673C40(pArg1->pD8);
    if (pArg1->pE8)
        sub_00000001436A2080(pArg1, 5, 2);
    sub_0000000143672B20(pArg1);
    if (pLocal1->p490)
    {
        pLocal1->p00 = *pLocal1->p478;
        if (pArg1->pE8)
            sub_00000001436A2110(pArg1, 5);
        do
        {
        } while (0);
        return 0;
    }
    pLocal1->p00 = nullptr;
    pArg1->n127C = 1;
    if (pLocal1->p70)
    {
        sub_0000000140B1D540(pArg1, pLocal1->p70);
        pLocal1->p70 = nullptr;
    }
    sub_0000000140B1C900(pArg1);
    do
    {
        gpfn_00000001418A86E8(pArg1->pD10);
        pArg1->pD10 = nullptr;
    } while (0);
    for (unsigned int nLocal4 = 0; nLocal4 < pArg1->nDB8; ++nLocal4)
    {
        sub_000000014367E850(&pArg1->atD40[(unsigned long long)nLocal4]);
    }
    pArg1->nDB8 = 0;
    if (pArg1->nAE3 && pLocal1->n4B0 != 2 && pLocal1->n4B4 != 2 && pLocal1->n5A8 != 1 && pLocal1->n5AC != 1 || pLocal1->n3A9 || nArg3 && !(pLocal1->p3E8->n84 & 0x200))
    {
        sub_0000000143697AF0(pLocal1, 1);
        sub_0000000140B15580(pArg1, pLocal1, 0);
        if (pArg1->pE8)
            sub_00000001436A2110(pArg1, 5);
        int nLocal5 = sub_0000000140B0C370(pArg1, (Object_143689AC0*)pLocal1, nArg3);
        if (nLocal2 == 0 && nLocal5 != 0)
            nLocal2 = nLocal5;
    }
    else
    {
        void* pLocal6 = pLocal1->n3A5 ? pLocal1->p100 : pLocal1->n3A4 ? pLocal1->p138 : pLocal1->n3AC ? pLocal1->pE0 : pLocal1->pB0;
        Object_143674120_2 tLocal7;
        sub_0000000140B1C750((char*)(&tLocal7), 256, (char const*)g_0000000141692228, pLocal1->n68, pLocal6);
        if (pArg1->pE8)
            sub_00000001436A2110(pArg1, 5);
        if (sub_0000000143684000(pArg1, pLocal1))
        {
            pArg1->nCE0 = pLocal1->n68;
            sub_0000000140B06A00(pArg1, g_0000000141637154, &tLocal7);
        }
        else
            pArg1->nCE0 = -1;
    }
    do
    {
        gpfn_00000001418A86E8(pArg1->pD08);
        pArg1->pD08 = nullptr;
    } while (0);
    sub_0000000140B0E090(pArg1);
    return nLocal2;
}
