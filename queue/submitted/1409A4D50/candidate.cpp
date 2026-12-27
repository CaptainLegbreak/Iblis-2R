// The Debug build's source for this function (Iblis-2R-Debug 0x1432CE950) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14101D360 {
struct Object_14101D360;
struct Object_14101D360
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    char _unk0x02[0x2];
    int n04;                                // 0x04
};

static __forceinline void* sub_000000014101D360(Object_14101D360* pArg1, unsigned char nArg2)
{
    pArg1->n00 = nArg2;
    pArg1->n01 = 0;
    pArg1->n04 = 0;
    return pArg1;
}

}
namespace dbg_1432C84B0 {
struct D2Record140A1D890Strc
{
    unsigned char pad0x00[0x34];        // 0x00
    int nField;                         // 0x34
};

static __forceinline int* sub_00000001432C84B0(D2Record140A1D890Strc* pRecord)
{
    return &pRecord->nField;
}

}
namespace dbg_1432D5980 {
static __forceinline void* sub_00000001432D5980(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D59F0 {
static __forceinline void* sub_00000001432D59F0(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D7700 {
static __forceinline int sub_00000001432D7700(void* pArg1)
{
    return 1;
}

}
namespace dbg_1432D1680 {
struct Object_1432D1680;
struct Object_1432D1680_1;
struct Object_1432D1680_2;
struct Object_1432D1680_3;
struct Object_1432D1680
{
    char _unk0x00[0x20];
    void* p20;                          // 0x20
    char _unk0x28[0x78];
    void* pA0;                          // 0xA0
    char _unk0xA8[0x58];
    void* p100;                         // 0x100
};
struct Object_1432D1680_1
{
    char _unk0x00[0x4];
    unsigned int n04;                   // 0x04
    char _unk0x08[0x4];
    unsigned char n0C;                  // 0x0C
};
struct Object_1432D1680_2
{
    void* _unk0x00[10];
    int n50;                            // 0x50
    int _unk0x54;
    void* p58;                          // 0x58
};
struct Object_1432D1680_3
{
    void* _unk0x00[2];
};
struct Interface_1432D1680
{
    virtual int vf0(void*, void*);
    virtual void vf1();
    virtual void vf2();
};
struct Interface_1432D1680_1
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(Object_1432D1680_3, void*);
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(Object_1432D1680_3, void*);
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual int vf33(Object_1432D1680_3, int, int);
};

extern char g_00000001416764E8[];   // 0x00000001416764E8
extern char g_00000001416764B8[];   // 0x00000001416764B8
// iblis: differs the debug build's source gives it this type
extern char g_00000001416763A8[];   // 0x00000001416763A8
static __forceinline void* sub_00000001432C84B0(void* a0) { return (void*)dbg_1432C84B0::sub_00000001432C84B0((dbg_1432C84B0::D2Record140A1D890Strc*)a0); }
static __forceinline void* sub_00000001432D5980(void* a0) { return (void*)dbg_1432D5980::sub_00000001432D5980((void*)a0); }
static __forceinline void* sub_00000001432D59F0(void* a0) { return (void*)dbg_1432D59F0::sub_00000001432D59F0((void*)a0); }
static __forceinline int sub_00000001432D7700(void* a0) { return dbg_1432D7700::sub_00000001432D7700((void*)a0); }

static __forceinline void sub_00000001432D1680(Object_1432D1680* pArg1)
{
    Object_1432D1680_1* pLocal1 = (Object_1432D1680_1*)sub_00000001432C84B0(pArg1->p20);
    void* pLocal2;
    if (pLocal1->n04 >= 1 && pArg1->pA0 && ((int (*)(int, void*, void*))pArg1->pA0)(0, g_00000001416764B8, sub_00000001432D5980(&pLocal2)) >= 0)
    {
        if (((Interface_1432D1680*)pLocal2)->vf0(g_00000001416763A8, sub_00000001432D59F0(&pArg1->p100)) >= 0)
        {
            int nLocal3 = 294;
            Object_1432D1680_2 tLocal4 = {};
            tLocal4.n50 = sub_00000001432D7700(&nLocal3);
            tLocal4.p58 = &nLocal3;
            ((Interface_1432D1680_1*)pArg1->p100)->vf12(*(Object_1432D1680_3*)g_00000001416764E8, &tLocal4);
            ((Interface_1432D1680_1*)pArg1->p100)->vf3(*(Object_1432D1680_3*)g_00000001416764E8, (void*)0xFFFFFFFFFFFFFFFFULL);
            if ((unsigned int)pLocal1->n0C >= 1)
            {
                int nLocal5 = ((Interface_1432D1680_1*)pArg1->p100)->vf33(*(Object_1432D1680_3*)g_00000001416764E8, 0, 1);
                nLocal5 = ((Interface_1432D1680_1*)pArg1->p100)->vf33(*(Object_1432D1680_3*)g_00000001416764E8, 1, 1);
            }
            if ((unsigned int)pLocal1->n0C >= 2)
            {
                ((Interface_1432D1680_1*)pArg1->p100)->vf33(*(Object_1432D1680_3*)g_00000001416764E8, 2, 1);
            }
            if ((unsigned int)pLocal1->n0C >= 3)
            {
                ((Interface_1432D1680_1*)pArg1->p100)->vf33(*(Object_1432D1680_3*)g_00000001416764E8, 3, 1);
            }
        }
        ((Interface_1432D1680*)pLocal2)->vf2();
    }
}

}
namespace dbg_1432D8F90 {
struct pmResult;
struct pmResult
{
    unsigned char code;                     // 0x00
    unsigned char source;                   // 0x01
    char _unk0x02[0x2];
    int systemCode;                         // 0x04
};

static __forceinline void* sub_00000001432D8F90(pmResult* pArg1, unsigned char nArg2, unsigned char nArg3, int nArg4)
{
    pArg1->code = nArg2;
    pArg1->source = nArg3;
    pArg1->systemCode = nArg4;
    return pArg1;
}

}
namespace dbg_1432D3CE0 {
static __forceinline void* sub_00000001432D8F90(void* a0, unsigned char a1, unsigned char a2, int a3) { return (void*)dbg_1432D8F90::sub_00000001432D8F90((dbg_1432D8F90::pmResult*)a0, (unsigned char)a1, (unsigned char)a2, a3); }

static __forceinline void* D2Value140ABE9B0Strc(void* pArg1, int hr)
{
    switch (hr)
    {
    case 0:
        sub_00000001432D8F90(pArg1, 0, 4, hr);
        return pArg1;
    case -2147024882:
        sub_00000001432D8F90(pArg1, 2, 4, hr);
        return pArg1;
    case -2005270527:
    case -2005270523:
    case -2005270522:
    case -2005270521:
    case -2005270496:
        sub_00000001432D8F90(pArg1, 3, 4, hr);
        return pArg1;
    }
    sub_00000001432D8F90(pArg1, 1, 4, hr);
    return pArg1;
}

}
typedef void (*Fn_1432CE950)();
struct Object_14101D360;
struct Object_1432CE950;
struct Object_1432CE950
{
    char _unk0x00[0x88];
    void* p88;                              // 0x88
    void* p90;                              // 0x90
    void* p98;                              // 0x98
    void* pA0;                              // 0xA0
    Fn_1432CE950 pA8;                       // 0xA8
    void* pB0;                              // 0xB0
    void* pB8;                              // 0xB8
    void* pC0;                              // 0xC0
    void* pC8;                              // 0xC8
    void* pD0;                              // 0xD0
};

static __forceinline void* sub_000000014101D360(Object_14101D360* a0, unsigned char a1) { return (void*)dbg_14101D360::sub_000000014101D360((dbg_14101D360::Object_14101D360*)a0, (unsigned char)a1); }
void* sub_00000001409A2A10(void*, void*, unsigned char, void*, void*, void*, ...);   // 0x00000001409A2A10
// iblis: differs the debug build's source gives it this prototype
static __forceinline void sub_00000001432D1680(void* a0) { dbg_1432D1680::sub_00000001432D1680((dbg_1432D1680::Object_1432D1680*)a0); }
static __forceinline void* D2Value140ABE9B0Strc(void* a0, int a1) { return (void*)dbg_1432D3CE0::D2Value140ABE9B0Strc((void*)a0, a1); }
extern "C" __declspec(dllimport) void FreeLibrary(void*);
extern "C" __declspec(dllimport) int GetLastError();
extern "C" __declspec(dllimport) void* GetProcAddress(void*, void*);
extern "C" __declspec(dllimport) void* LoadLibraryW(void*);

namespace pm_dxgi { namespace Instance { void* Init(Object_1432CE950* pArg1, Object_14101D360* pArg2); } }

// 0x00000001409A4D50
void* pm_dxgi::Instance::Init(Object_1432CE950* pArg1, Object_14101D360* pArg2)
{
    pArg1->p88 = LoadLibraryW((void*)L"dxgi.dll");
    if (!pArg1->p88)
    {
        void* pLocal1;
        sub_00000001409A2A10(pArg1, pArg2, 2, (void*)"pm_dxgi::Instance::Init", *(void**)D2Value140ABE9B0Strc(&pLocal1, GetLastError()), (void*)"LoadLibrary(%s) Failed", "dxgi.dll");
        return pArg2;
    }
    pArg1->p90 = GetProcAddress(pArg1->p88, (void*)"CreateDXGIFactory1");
    if (!pArg1->p90)
    {
        void* pLocal2;
        sub_00000001409A2A10(pArg1, pArg2, 2, (void*)"pm_dxgi::Instance::Init", *(void**)D2Value140ABE9B0Strc(&pLocal2, GetLastError()), (void*)"GetProcAddress(%s) Failed", "CreateDXGIFactory1");
        return pArg2;
    }
    pArg1->p98 = GetProcAddress(pArg1->p88, (void*)"CreateDXGIFactory2");
    pArg1->pA0 = GetProcAddress(pArg1->p88, (void*)"DXGIGetDebugInterface1");
    pArg1->pA8 = (Fn_1432CE950)GetProcAddress(pArg1->p88, (void*)"DXGIDeclareAdapterRemovalSupport");
    if (pArg1->pA8)
        pArg1->pA8();
    pArg1->pB0 = LoadLibraryW((void*)L"SetupAPI.dll");
    if (pArg1->pB0)
    {
        pArg1->pB8 = GetProcAddress(pArg1->pB0, (void*)"SetupDiGetClassDevsW");
        pArg1->pC0 = GetProcAddress(pArg1->pB0, (void*)"SetupDiDestroyDeviceInfoList");
        pArg1->pC8 = GetProcAddress(pArg1->pB0, (void*)"SetupDiEnumDeviceInfo");
        pArg1->pD0 = GetProcAddress(pArg1->pB0, (void*)"SetupDiGetDevicePropertyW");
        if (!pArg1->pB8 || !pArg1->pC0 || !pArg1->pC8 || !pArg1->pD0)
        {
            FreeLibrary(pArg1->pB0);
            pArg1->pB0 = nullptr;
        }
    }
    sub_00000001432D1680(pArg1);
    sub_000000014101D360(pArg2, 0);
    return pArg2;
}
