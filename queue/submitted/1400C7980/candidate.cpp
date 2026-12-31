#include "D2Assert.h"
// The Debug build's source for this function (Iblis-2R-Debug 0x14053FD70) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14039D1F0 {
struct Object_14039D1F0;
struct Object_14039D1F0
{
    char _unk0x00[0x78];
    void* p78;                          // 0x78
};

#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014039D1F0(void* pArg1)
{
    if (!pArg1)
    {
        return 0;
    }
    Object_14039D1F0* pLocal1 = (Object_14039D1F0*)pArg1;
    pLocal1 || (_wassert(L"ptUnit", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\CUnit.cpp", 0x75C), 0);
    return pLocal1->p78;
}
#undef _wassert
}
namespace dbg_14054BB40 {
static __forceinline long long sub_000000014054BB40(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_14054BCA0 {
struct Object_1403EE820;
struct Object_1403EE820_1;
struct Object_1403EE820_1
{
    Object_1403EE820* p00;                  // 0x00
    void* p08;                              // 0x08
};
struct Object_1403EE820
{
    char _unk0x00[0x10];
};

static __forceinline void* sub_000000014054BCA0(Object_1403EE820_1* pArg1)
{
    return &pArg1->p00[(long long)pArg1->p08];
}

}
namespace dbg_1405471D0 {
static __forceinline void sub_00000001405471D0(void* pArg1, void* pArg2, unsigned char nArg3)
{
}

}
namespace dbg_140547D80 {
struct Object_1403EB950;
struct Object_1403EB950
{
    long long _unk0x00[2];
};

extern "C" void* memcpy(void*, const void*, unsigned long long);

static __forceinline void* sub_0000000140547D80(void* pArg1, void* pArg2, void* pArg3)
{
    unsigned long long nLocal1 = (long long)((char*)pArg2 - (char*)pArg1) >> 4;
    memcpy(pArg3, pArg1, nLocal1 * 16);
    return &((Object_1403EB950*)pArg3)[nLocal1];
}

}
namespace dbg_14054BCC0 {
struct Object_14054BCC0;
struct Object_14054BCC0_1;
struct Object_14054BCC0_2;
struct Object_14054BCC0_2
{
    Object_14054BCC0_1* p00;                // 0x00
    long long n08;                          // 0x08
};
struct Object_14054BCC0_1
{
    char _unk0x00[0x10];
};
struct Object_14054BCC0
{
    char _unk0x00[0x10];
    unsigned char n10;                      // 0x10
};

static __forceinline void sub_00000001405471D0(void* a0, void* a1, unsigned char a2) { dbg_1405471D0::sub_00000001405471D0((void*)a0, (void*)a1, (unsigned char)a2); }
static __forceinline void* sub_0000000140547D80(void* a0, void* a1, void* a2) { return (void*)dbg_140547D80::sub_0000000140547D80((void*)a0, (void*)a1, (void*)a2); }

static __forceinline void* sub_000000014054BCC0(Object_14054BCC0_2* pArg1, Object_14054BCC0* pArg2)
{
    Object_14054BCC0* pLocal1 = pArg2;
    void* pLocal2 = sub_0000000140547D80(&pLocal1->n10, &pArg1->p00[pArg1->n08], pLocal1);
    unsigned char nLocal3;
    sub_00000001405471D0(pLocal2, &pArg1->p00[pArg1->n08], nLocal3);
    --pArg1->n08;
    return pLocal1;
}

}
namespace dbg_14053FCB0 {
struct Object_14053FCB0;
struct Object_14053FCB0_1;
struct Object_14053FCB0_1
{
    char _unk0x00[0x8];
    void* p08;                              // 0x08
};
struct Object_14053FCB0
{
    char _unk0x00[0x28];
    unsigned char n28;                      // 0x28
};

static __forceinline void* sub_000000014039D1F0(void* a0) { return (void*)dbg_14039D1F0::sub_000000014039D1F0((void*)a0); }
static __forceinline void* sub_000000014054BB40(void* a0) { return (void*)(unsigned long long)dbg_14054BB40::sub_000000014054BB40((char*)a0); }
static __forceinline void* sub_000000014054BCA0(void* a0) { return (void*)dbg_14054BCA0::sub_000000014054BCA0((dbg_14054BCA0::Object_1403EE820_1*)a0); }
static __forceinline void* sub_000000014054BCC0(void* a0, void* a1) { return (void*)dbg_14054BCC0::sub_000000014054BCC0((dbg_14054BCC0::Object_14054BCC0_2*)a0, (dbg_14054BCC0::Object_14054BCC0*)a1); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline int sub_000000014053FCB0(void* pGfxInfo, void* pArg2)
{
    Object_14053FCB0* pLocal1 = (Object_14053FCB0*)pGfxInfo;
    (void)(pLocal1 || (_wassert((wchar_t const*)L"ptGfxInfo", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Engine\\Gfx.cpp", 0x50D), 0));
    void* pLocal2 = &pLocal1->n28;
    for (Object_14053FCB0_1* pLocal3 = (Object_14053FCB0_1*)sub_000000014054BB40(pLocal2); (void*)pLocal3 != (void*)sub_000000014054BCA0(pLocal2); ++pLocal3)
    {
        if (pLocal3->p08 == pArg2)
        {
            sub_000000014054BCC0(pLocal2, pLocal3);
            return 1;
        }
    }
    return 0;
}
#undef _wassert
}
namespace dbg_140548F50 {
static __forceinline bool sub_0000000140548F50(unsigned int* pArg1, int nArg2)
{
    return *pArg1 < nArg2;
}

}
namespace dbg_140546630 {
static __forceinline bool sub_0000000140548F50(void* a0, int a1) { return dbg_140548F50::sub_0000000140548F50((unsigned int*)a0, a1); }

static __forceinline bool sub_0000000140546630(void* pArg1, void* pArg2, int* pArg3)
{
    return sub_0000000140548F50(pArg2, *pArg3);
}

}
namespace dbg_140546E20 {
struct Object_140546E20;
struct Object_140546E20
{
    char _unk0x00[0x10];
};

static __forceinline void sub_0000000140546E20(Object_140546E20** pArg1, void* pArg2, unsigned char nArg3)
{
    *pArg1 = &(*pArg1)[(long long)pArg2];
}

}
namespace dbg_140547390 {
static __forceinline void sub_0000000140546E20(void* a0, void* a1, unsigned char a2) { dbg_140546E20::sub_0000000140546E20((dbg_140546E20::Object_140546E20**)a0, (void*)a1, (unsigned char)a2); }

static __forceinline void sub_0000000140547390(void* pArg1, void* pArg2)
{
    unsigned char nLocal1 = 0;   // the iterator category tag, which nothing reads
    sub_0000000140546E20(pArg1, pArg2, nLocal1);
}

}
namespace dbg_1405471F0 {
static __forceinline void* sub_00000001405471F0(void* pArg1, void* pArg2, unsigned char nArg3)
{
    return (void*)((long long)pArg2 - (long long)pArg1 >> 4);
}

}
namespace dbg_1405479C0 {
static __forceinline void* sub_00000001405471F0(void* a0, void* a1, unsigned char a2) { return (void*)dbg_1405471F0::sub_00000001405471F0((void*)a0, (void*)a1, (unsigned char)a2); }

static __forceinline void* sub_00000001405479C0(void* pArg1, void* pArg2)
{
    unsigned char nLocal1 = 0;   // the iterator category tag, which nothing reads
    return (void*)sub_00000001405471F0(pArg1, pArg2, nLocal1);
}

}
namespace dbg_140547AA0 {
struct Object_140547AA0;
struct Object_140547AA0
{
    char _unk0x00[0x10];
};

static __forceinline bool sub_0000000140546630(void* a0, void* a1, int* a2) { return dbg_140546630::sub_0000000140546630((void*)a0, (void*)a1, (int*)a2); }
static __forceinline void sub_0000000140547390(void* a0, void* a1) { dbg_140547390::sub_0000000140547390((void*)a0, (void*)a1); }
static __forceinline void* sub_00000001405479C0(void* a0, void* a1) { return (void*)dbg_1405479C0::sub_00000001405479C0((void*)a0, (void*)a1); }

static __forceinline void* sub_0000000140547AA0(Object_140547AA0* pArg1, Object_140547AA0* pArg2, void* pArg3, unsigned char nArg4)
{
    while (pArg1 != pArg2)
    {
        Object_140547AA0* pLocal1 = pArg1;
        sub_0000000140547390(&pLocal1, (void*)((long long)sub_00000001405479C0(pArg1, pArg2) / 2));
        if (sub_0000000140546630(&nArg4, pLocal1, (int*)pArg3))
        {
            pArg1 = pLocal1;
            ++pArg1;
        }
        else
            pArg2 = pLocal1;
    }
    return pArg1;
}

}
namespace dbg_140547A60 {
static __forceinline void* sub_0000000140547AA0(void* a0, void* a1, void* a2, unsigned char a3) { return (void*)dbg_140547AA0::sub_0000000140547AA0((dbg_140547AA0::Object_140547AA0*)a0, (dbg_140547AA0::Object_140547AA0*)a1, (void*)a2, (unsigned char)a3); }

static __forceinline void* sub_0000000140547A60(void* pArg1, void* pArg2, void* pArg3)
{
    unsigned char nLocal1 = 0;   // the iterator category tag, which nothing reads
    return sub_0000000140547AA0(pArg1, pArg2, pArg3, nLocal1);
}

}
struct Object_14053FD70;
struct Object_14053FD70_1;
struct Object_14053FD70_1
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    void* p08;                              // 0x08
};
struct Object_14053FD70
{
    char _unk0x00[0x28];
    unsigned char n28;                      // 0x28
};

static __forceinline void* sub_000000014039D1F0(void* a0) { return (void*)dbg_14039D1F0::sub_000000014039D1F0((void*)a0); }
static __forceinline int sub_000000014053FCB0(void* a0, void* a1) { return dbg_14053FCB0::sub_000000014053FCB0((void*)a0, (void*)a1); }
static __forceinline void* sub_0000000140547A60(void* a0, void* a1, void* a2) { return (void*)dbg_140547A60::sub_0000000140547A60((void*)a0, (void*)a1, (void*)a2); }
struct Object_1400C5E40;
int sub_00000001400C5E40(Object_1400C5E40*);   // 0x00000001400C5E40
static __forceinline int Ask_sub_00000001400C5E40(Object_1400C5E40* a0) { return sub_00000001400C5E40(a0); }
static __forceinline int Call_sub_00000001400C5E40(void* a0) { return (int)Ask_sub_00000001400C5E40((Object_1400C5E40*)a0); }
static __forceinline void* sub_000000014054BB40(void* a0) { return (void*)(unsigned long long)dbg_14054BB40::sub_000000014054BB40((char*)a0); }
static __forceinline void* sub_000000014054BCA0(void* a0) { return (void*)dbg_14054BCA0::sub_000000014054BCA0((dbg_14054BCA0::Object_1403EE820_1*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

// 0x00000001400C7980
int sub_00000001400C7980(void* pArg1, int nArg2, Object_14053FD70_1** pArg3, int nArg4)
{
    Object_14053FD70* pLocal1 = (Object_14053FD70*)sub_000000014039D1F0(pArg1);
    (void)(pLocal1 || (_wassert((wchar_t const*)L"ptGfxInfo", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Engine\\Gfx.cpp", 0x525), 0));
    if (nArg4 == -1)
        nArg4 = Call_sub_00000001400C5E40(pArg1);
    void* pLocal2 = &pLocal1->n28;
    void* pLocal3 = sub_000000014054BCA0(pLocal2);
    void* pLocal4 = sub_000000014054BB40(pLocal2);
    Object_14053FD70_1* pLocal5 = (Object_14053FD70_1*)sub_0000000140547A60(pLocal4, pLocal3, &nArg4);
    if ((void*)pLocal5 != (void*)sub_000000014054BCA0(pLocal2) && pLocal5->n00 == nArg4)
    {
        if (pLocal5->n04 == nArg2)
        {
            *pArg3 = pLocal5;
            return 0;
        }
        else
        {
            void* pGfxInfo = sub_000000014039D1F0(pArg1);
            void* pKey = pLocal5->p08;
            *pArg3 = nullptr;
            (void)(sub_000000014053FCB0(pGfxInfo, pKey) || 0 || (_wassert((wchar_t const*)"0", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Engine\\Gfx.cpp", 0x539), 0));
            return 1;
        }
    }
    return 1;
}
