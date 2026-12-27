// The Debug build's source for this function (Iblis-2R-Debug 0x1405F3080) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "intrin.h"
#include "D2Assert.h"
#pragma intrinsic(_ReturnAddress)
// The verified leaf, kept here so that the compiler sees that it leaves the registers alone, as the original's
// whole-program build did.
namespace Fog { static __declspec(noinline) const char* FOG_GetReturnAddress(); }
// 0x000000014074FF70
const char* Fog::FOG_GetReturnAddress()
{
    return static_cast<const char*>(_ReturnAddress());
}
#define FOG_GetReturnAddress() Fog::FOG_GetReturnAddress()
struct D2AssertSite;
namespace dbg_1403341C0 {
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern D2ClientGlobalsStrc g_0000000141C780F0;   // 0x0000000141C780F0

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams()
{
    return &g_0000000141C780F0;
}

}
namespace dbg_1405F7C00 {
extern "C" void* memset(void*, int, unsigned long long);

static __forceinline void* sub_00000001405F7C00(void* pArg1, unsigned long long nArg2)
{
    memset(pArg1, 0, nArg2 << 2);
    return (int*)pArg1 + (nArg2);
}

}
namespace dbg_1405F7BA0 {
static __forceinline void* sub_00000001405F7C00(void* a0, void* a1) { return (void*)dbg_1405F7C00::sub_00000001405F7C00((void*)a0, (unsigned long long)(unsigned long long)a1); }

static __forceinline void* sub_00000001405F7BA0(void* pArg1)
{
    return sub_00000001405F7C00(pArg1, (void*)3);
}

}
namespace dbg_1405F7BD0 {
static __forceinline void* sub_00000001405F7C00(void* a0, void* a1) { return (void*)dbg_1405F7C00::sub_00000001405F7C00((void*)a0, (unsigned long long)(unsigned long long)a1); }

static __forceinline void* sub_00000001405F7BD0(void* pArg1)
{
    return sub_00000001405F7C00(pArg1, (void*)8);
}

}
namespace dbg_1405F7C50 {
static __forceinline void* sub_00000001405F7C00(void* a0, void* a1) { return (void*)dbg_1405F7C00::sub_00000001405F7C00((void*)a0, (unsigned long long)(unsigned long long)a1); }

static __forceinline void* sub_00000001405F7C50(void* pArg1)
{
    return sub_00000001405F7C00(pArg1, (void*)16);
}

}
namespace dbg_1405F7C80 {
static __forceinline void* sub_00000001405F7C00(void* a0, void* a1) { return (void*)dbg_1405F7C00::sub_00000001405F7C00((void*)a0, (unsigned long long)(unsigned long long)a1); }

static __forceinline void* sub_00000001405F7C80(void* pArg1)
{
    return sub_00000001405F7C00(pArg1, (void*)20);
}

}
namespace dbg_140388CA0 {
static __forceinline int sub_0000000140388CA0(unsigned char nValue)
{
    return nValue;
}

}
namespace dbg_140949B90 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)

struct Element_140949B90
{
    char aData[0x10];
};
struct Array_140949B90
{
    Element_140949B90 m_data[4];
    Element_140949B90& operator[](unsigned long long n);
};

__forceinline Element_140949B90& Array_140949B90::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < 4, "n < N", "n", sub_0000000140334FE0, n, 4);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140959A50 {
static __forceinline long long sub_0000000140959A50(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
static __forceinline unsigned char sub_0000000140388CA0(unsigned char a0) { return (unsigned char)dbg_140388CA0::sub_0000000140388CA0((unsigned char)a0); }
static __forceinline void* sub_0000000140949B90(void* a0, void* a1) { return (void*)&((dbg_140949B90::Array_140949B90*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_0000000140959A50(void* a0) { return (void*)(unsigned long long)dbg_140959A50::sub_0000000140959A50((char*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    sub_0000000140388CA0(nArg1) >= sub_0000000140388CA0(1) && sub_0000000140388CA0(nArg1) <= sub_0000000140388CA0(3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return (D2DataTablesStrc const*)sub_0000000140959A50(sub_0000000140949B90(g_aDataTables, (void*)(unsigned long long)(unsigned int)sub_0000000140388CA0(nArg1)));
}
#undef _wassert
}
namespace dbg_140B0CD90 {
static __forceinline long long sub_0000000140B0CD90(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140B09CA0 {
struct D2DataTablesStrc;
struct Object_140B09CA0;
struct Object_140B09CA0_1;
struct Object_140B09CA0_1
{
    char _unk0x00[0x24];
};
struct Object_140B09CA0
{
    char _unk0x00[0x24];
};
struct D2DataTablesStrc
{
    char _unk0x00[0x19C8];
    unsigned char n19C8;                    // 0x19C8
    char _unk0x19C9[0x17];
    Object_140B09CA0* p19E0;                // 0x19E0
    Object_140B09CA0_1* p19E8;              // 0x19E8
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140B0CD90(void* a0) { return (void*)(unsigned long long)dbg_140B0CD90::sub_0000000140B0CD90((char*)a0); }

static __forceinline void* sub_0000000140B09CA0(unsigned char nArg1, int nArg2, int nArg3)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    if ((unsigned long long)(unsigned int)nArg2 >= (unsigned long long)sub_0000000140B0CD90(&pLocal1->n19C8))
        return nullptr;
    switch (nArg3)
    {
    case 0:
        return &pLocal1->p19E0[(unsigned long long)(unsigned int)nArg2];
    case 1:
        return &pLocal1->p19E8[(unsigned long long)(unsigned int)nArg2];
    }
    return nullptr;
}

}
namespace dbg_140B09D40 {
struct D2DataTablesStrc;
struct Object_140B09D40;
struct Object_140B09D40_1;
struct Object_140B09D40_1
{
    char _unk0x00[0x24];
};
struct Object_140B09D40
{
    char _unk0x00[0x24];
};
struct D2DataTablesStrc
{
    char _unk0x00[0x19F0];
    unsigned char n19F0;                    // 0x19F0
    char _unk0x19F1[0x17];
    Object_140B09D40* p1A08;                // 0x1A08
    Object_140B09D40_1* p1A10;              // 0x1A10
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140B0CD90(void* a0) { return (void*)(unsigned long long)dbg_140B0CD90::sub_0000000140B0CD90((char*)a0); }

static __forceinline void* sub_0000000140B09D40(unsigned char nArg1, int nArg2, int nArg3)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    if ((unsigned long long)(unsigned int)nArg2 >= (unsigned long long)sub_0000000140B0CD90(&pLocal1->n19F0))
        return nullptr;
    switch (nArg3)
    {
    case 0:
        return &pLocal1->p1A08[(unsigned long long)(unsigned int)nArg2];
    case 1:
        return &pLocal1->p1A10[(unsigned long long)(unsigned int)nArg2];
    }
    return nullptr;
}

}
namespace dbg_140B09DE0 {
struct D2DataTablesStrc;
struct Object_140B09DE0;
struct Object_140B09DE0_1;
struct Object_140B09DE0_1
{
    char _unk0x00[0x24];
};
struct Object_140B09DE0
{
    char _unk0x00[0x24];
};
struct D2DataTablesStrc
{
    char _unk0x00[0x1A18];
    unsigned char n1A18;                    // 0x1A18
    char _unk0x1A19[0x17];
    Object_140B09DE0* p1A30;                // 0x1A30
    Object_140B09DE0_1* p1A38;              // 0x1A38
};

static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140B0CD90(void* a0) { return (void*)(unsigned long long)dbg_140B0CD90::sub_0000000140B0CD90((char*)a0); }

static __forceinline void* sub_0000000140B09DE0(unsigned char nArg1, int nArg2, int nArg3)
{
    D2DataTablesStrc* pLocal1 = (D2DataTablesStrc*)DATATBLS_GetDataTables(nArg1);
    if ((unsigned long long)(unsigned int)nArg2 >= (unsigned long long)sub_0000000140B0CD90(&pLocal1->n1A18))
        return nullptr;
    switch (nArg3)
    {
    case 0:
        return &pLocal1->p1A30[(unsigned long long)(unsigned int)nArg2];
    case 1:
        return &pLocal1->p1A38[(unsigned long long)(unsigned int)nArg2];
    }
    return nullptr;
}

}
namespace dbg_140B0BE20 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)

struct Element_140949DB0
{
    char aData[0x24];
};
struct Vector_140949DB0
{
    Element_140949DB0* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_140949DB0& operator[](unsigned long long n);
};

__forceinline Element_140949DB0& Vector_140949DB0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140B09E80 {
struct D2DataTablesStrc;
struct Object_140B09E80;
struct Object_140B09E80
{
    char _unk0x00[0x1A40];
    unsigned char n1A40;                // 0x1A40
};

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140B0BE20(void* a0, void* a1) { return (void*)&((dbg_140B0BE20::Vector_140949DB0*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }

static __forceinline void* sub_0000000140B09E80(unsigned char nArg1, unsigned char nArg2)
{
    Object_140B09E80* pLocal1 = (Object_140B09E80*)DataTablesGetInstance(nArg1);
    void* pLocal2 = &pLocal1->n1A40;
    return sub_0000000140B0BE20(pLocal2, (void*)(unsigned long long)(unsigned int)nArg2);
}

}
namespace dbg_140B09ED0 {
struct D2DataTablesStrc;
struct Object_140B09ED0;
struct Object_140B09ED0
{
    char _unk0x00[0x1A58];
    unsigned char n1A58;                    // 0x1A58
};

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140B0BE20(void* a0, void* a1) { return (void*)&((dbg_140B0BE20::Vector_140949DB0*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }

static __forceinline void* sub_0000000140B09ED0(unsigned char nArg1, int nArg2)
{
    Object_140B09ED0* pLocal1 = (Object_140B09ED0*)DataTablesGetInstance(nArg1);
    void* pLocal2 = &pLocal1->n1A58;
    return sub_0000000140B0BE20(pLocal2, (void*)(unsigned long long)(unsigned int)nArg2);
}

}
struct D2ClientGlobalsStrc;
struct Object_1405F3080;
struct Object_1405F3080
{
    char _unk0x00[0x20];
    int n20;                                // 0x20
};
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x9CF];
    unsigned char n9CF;                     // 0x9CF
};

extern int g_0000000141DEA9D0[];   // 0x0000000141DEA9D0
extern int g_0000000141DEAA50[];   // 0x0000000141DEAA50
extern int g_0000000141DEAA10[];   // 0x0000000141DEAA10
extern int g_0000000141DEAAA0[];   // 0x0000000141DEAAA0
extern int g_0000000141DEAAC0[];   // 0x0000000141DEAAC0
static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams() { return (D2ClientGlobalsStrc*)dbg_1403341C0::GetGlobalInitParams(); }
static __forceinline void* sub_00000001405F7BA0(void* a0) { return (void*)dbg_1405F7BA0::sub_00000001405F7BA0((void*)a0); }
static __forceinline void* sub_00000001405F7BD0(void* a0) { return (void*)dbg_1405F7BD0::sub_00000001405F7BD0((void*)a0); }
static __forceinline void* sub_00000001405F7C50(void* a0) { return (void*)dbg_1405F7C50::sub_00000001405F7C50((void*)a0); }
static __forceinline void* sub_00000001405F7C80(void* a0) { return (void*)dbg_1405F7C80::sub_00000001405F7C80((void*)a0); }
static __forceinline void* sub_0000000140B09CA0(unsigned char a0, int a1, int a2) { return (void*)dbg_140B09CA0::sub_0000000140B09CA0((unsigned char)a0, a1, a2); }
static __forceinline void* sub_0000000140B09D40(unsigned char a0, int a1, int a2) { return (void*)dbg_140B09D40::sub_0000000140B09D40((unsigned char)a0, a1, a2); }
static __forceinline void* sub_0000000140B09DE0(unsigned char a0, int a1, int a2) { return (void*)dbg_140B09DE0::sub_0000000140B09DE0((unsigned char)a0, a1, a2); }
static __forceinline void* sub_0000000140B09E80(unsigned char a0, unsigned char a1) { return (void*)dbg_140B09E80::sub_0000000140B09E80((unsigned char)a0, (unsigned char)a1); }
static __forceinline void* sub_0000000140B09ED0(unsigned char a0, int a1) { return (void*)dbg_140B09ED0::sub_0000000140B09ED0((unsigned char)a0, a1); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

// 0x00000001400F2FD0
void sub_00000001400F2FD0()
{
    unsigned char nLocal1 = GetGlobalInitParams()->n9CF;
    sub_00000001405F7C50(g_0000000141DEA9D0);
    Object_1405F3080* pLocal2 = nullptr;
    unsigned int nLocal3 = 0;
    for (; nLocal3 < 16; ++nLocal3)
    {
        pLocal2 = (Object_1405F3080*)sub_0000000140B09E80(nLocal1, (unsigned char)nLocal3);
        (void)(pLocal2 || (_wassert((wchar_t const*)L"ptToken", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Engine\\GfxUtil.cpp", 57), 0));
        g_0000000141DEA9D0[(unsigned long long)nLocal3] = pLocal2->n20;
    }
    sub_00000001405F7C80(g_0000000141DEAA50);
    nLocal3 = 0;
    for (; nLocal3 < 20; ++nLocal3)
    {
        pLocal2 = (Object_1405F3080*)sub_0000000140B09CA0(nLocal1, nLocal3, 1);
        (void)(pLocal2 || (_wassert((wchar_t const*)L"ptToken", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Engine\\GfxUtil.cpp", 66), 0));
        g_0000000141DEAA50[(unsigned long long)nLocal3] = pLocal2->n20;
    }
    sub_00000001405F7C50(g_0000000141DEAA10);
    nLocal3 = 0;
    for (; nLocal3 < 16; ++nLocal3)
    {
        pLocal2 = (Object_1405F3080*)sub_0000000140B09D40(nLocal1, nLocal3, 1);
        (void)(pLocal2 || (_wassert((wchar_t const*)L"ptToken", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Engine\\GfxUtil.cpp", 75), 0));
        g_0000000141DEAA10[(unsigned long long)nLocal3] = pLocal2->n20;
    }
    sub_00000001405F7BD0(g_0000000141DEAAA0);
    nLocal3 = 0;
    for (; nLocal3 < 8; ++nLocal3)
    {
        pLocal2 = (Object_1405F3080*)sub_0000000140B09DE0(nLocal1, nLocal3, 1);
        (void)(pLocal2 || (_wassert((wchar_t const*)L"ptToken", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Engine\\GfxUtil.cpp", 84), 0));
        g_0000000141DEAAA0[(unsigned long long)nLocal3] = pLocal2->n20;
    }
    sub_00000001405F7BA0(g_0000000141DEAAC0);
    nLocal3 = 0;
    for (; nLocal3 < 3; ++nLocal3)
    {
        pLocal2 = (Object_1405F3080*)sub_0000000140B09ED0(nLocal1, nLocal3);
        (void)(pLocal2 || (_wassert((wchar_t const*)L"ptToken", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Engine\\GfxUtil.cpp", 93), 0));
        g_0000000141DEAAC0[(unsigned long long)nLocal3] = pLocal2->n20;
    }
}
