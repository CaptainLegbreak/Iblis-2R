// The Debug build's source for this function (Iblis-2R-Debug 0x1442B1E90) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
extern "C" void __cdecl free(void*);   // 0x00000001414E8158
// iblis: differs the parameters the caller really passes, and types of this unit
namespace dbg_1442B1670 {
static __forceinline int sub_00000001442B1670(void* pArg1)
{
    int nLocal1 = 1;
    return nLocal1 == 0 ? 1 : 0;
}

}
namespace dbg_1442BA720 {
static __forceinline void sub_00000001442BA720(void* pArg1)
{
    if (pArg1)
    {
        void* pLocal1 = ((void**)pArg1)[-1];
        free(pLocal1);
    }
}

}
namespace dbg_1442C05F0 {
struct D2ClientGlobalsStrc
{
    char _unk0x00[0x08];
};

extern D2ClientGlobalsStrc g_0000000141C375D0;   // 0x0000000141C375D0

static __forceinline D2ClientGlobalsStrc* GetGlobalInitParams()
{
    return &g_0000000141C375D0;
}

}
namespace dbg_1442C0D40 {
struct Object_1442C0D40;
struct Object_1442C0D40
{
    char _unk0x00[0x1168];
    void* p1168;                            // 0x1168
    void* p1170;                            // 0x1170
};

static __forceinline void sub_00000001442BA720(void* a0) { dbg_1442BA720::sub_00000001442BA720((void*)a0); }
void sub_0000000140DBCDD0(void*);   // 0x0000000140DBCDD0

static __forceinline void sub_00000001442C0D40(Object_1442C0D40* pArg1)
{
    sub_0000000140DBCDD0(pArg1);
    sub_00000001442BA720(pArg1->p1168);
    pArg1->p1168 = nullptr;
    sub_00000001442BA720(pArg1->p1170);
    pArg1->p1170 = nullptr;
}

}
namespace dbg_1442C1910 {
struct Object_1442C1910;
struct Object_1442C1910_1;
struct Object_1442C1910_1
{
    void* p00;                              // 0x00
    char _unk0x08[0x10];
};
struct Object_1442C1910
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    Object_1442C1910_1* p08;                // 0x08
};

extern char g_0000000149CAA4A0[];
extern char g_0000000149CAA548[];
#define _wassert(...) ((void)0)
static __forceinline void sub_00000001442BA720(void* a0) { dbg_1442BA720::sub_00000001442BA720((void*)a0); }

static __forceinline void sub_00000001442C1910(Object_1442C1910* pArg1)
{
    (void)(pArg1 || (_wassert((wchar_t const*)g_0000000149CAA548, (wchar_t const*)g_0000000149CAA4A0, 30), 0));
    for (int nLocal1 = 0; nLocal1 < pArg1->n00; ++nLocal1)
    {
        sub_00000001442BA720(pArg1->p08[nLocal1].p00);
        pArg1->p08[nLocal1].p00 = nullptr;
    }
    sub_00000001442BA720(pArg1->p08);
    pArg1->p08 = nullptr;
}
#undef _wassert
}
typedef void (*Fn_1442B1E90)(void*);
struct Object_1442B1E90;
struct Object_1442B1E90_1;
struct Object_1442B1E90_2;
struct Object_1442B1E90_3;
struct Object_1442C1140;
struct Object_1442C1910;
struct Object_1442CECC0;
struct Object_1442B1E90_3
{
    Object_1442CECC0* p00;                  // 0x00
    char _unk0x08[0x30];
    void* p38;                              // 0x38
    char _unk0x40[0x8];
    unsigned char n48;                      // 0x48
    char _unk0x49[0x27];
    unsigned char n70;                      // 0x70
};
struct Object_1442B1E90_2
{
    char _unk0x00[0x28];
    Fn_1442B1E90 p28;                       // 0x28
};
struct Object_1442B1E90_1
{
    char _unk0x00[0x18];
    Object_1442B1E90_3* p18;                // 0x18
    char _unk0x20[0x10];
};
struct Object_1442B1E90
{
    char _unk0x00[0x1C0];
    Object_1442B1E90_1* p1C0;               // 0x1C0
    int n1C8;                               // 0x1C8
    char _unk0x1CC[0x384];
    Object_1442C1140* p550;                 // 0x550
};
struct Object_1442CECC0
{
    char _unk0x00[0x270];
    unsigned char n270;                     // 0x270
};
struct Object_1442C1140
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0xC6F];
    unsigned char nC70;                     // 0xC70
};

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);
static __forceinline int sub_00000001442B1670(void* a0) { return dbg_1442B1670::sub_00000001442B1670((void*)a0); }
static __forceinline void sub_00000001442BA720(void* a0) { dbg_1442BA720::sub_00000001442BA720((void*)a0); }
static __forceinline void* sub_00000001442C05F0() { return (void*)dbg_1442C05F0::GetGlobalInitParams(); }
static __forceinline void sub_00000001442C0D40(void* a0) { dbg_1442C0D40::sub_00000001442C0D40((dbg_1442C0D40::Object_1442C0D40*)a0); }
void sub_0000000140DBCCE0(Object_1442C1140*);   // 0x0000000140DBCCE0
static __forceinline void sub_00000001442C1910(Object_1442C1910* a0) { dbg_1442C1910::sub_00000001442C1910((dbg_1442C1910::Object_1442C1910*)a0); }
void sub_0000000140DBD700(Object_1442CECC0*);   // 0x0000000140DBD700

// 0x0000000140DB2380
int sub_0000000140DB2380(Object_1442B1E90* pArg1)
{
    if (pArg1->p1C0)
    {
        int nLocal1 = 0;
        for (; nLocal1 < pArg1->n1C8; ++nLocal1)
        {
            Object_1442B1E90_1* pLocal2 = &pArg1->p1C0[nLocal1];
            ((Object_1442B1E90_2*)sub_00000001442C05F0())->p28(pLocal2);
        }
        nLocal1 = 0;
        for (; nLocal1 < pArg1->n1C8; ++nLocal1)
        {
            Object_1442B1E90_1* pLocal3 = &pArg1->p1C0[nLocal1];
            Object_1442B1E90_3* pLocal4 = pLocal3->p18;
            sub_00000001442C0D40(&pLocal4->p00->n270);
            sub_0000000140DBD700(pLocal4->p00);
            sub_00000001442BA720(pLocal4->p38);
            DeleteCriticalSection((CRITICAL_SECTION*)&pLocal4->n48);
            sub_00000001442B1670(&pLocal4->n70);
            sub_00000001442BA720(pLocal4);
        }
        DeleteCriticalSection((CRITICAL_SECTION*)&pArg1->p550->n00);
    }
    if (pArg1->p550)
    {
        sub_0000000140DBCCE0(pArg1->p550);
        sub_00000001442C1910((Object_1442C1910*)(&pArg1->p550->nC70));
    }
    sub_00000001442BA720(pArg1->p1C0);
    sub_00000001442BA720(pArg1->p550);
    sub_00000001442BA720(pArg1);
    return 0;
}
