// The Debug build's source for this function (Iblis-2R-Debug 0x1432CFE00) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1432C4B90 {
static __forceinline long long sub_00000001432C4B90(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_1432C4C70 {
struct Object_140397860;
struct Object_140397860
{
    void** p00;                             // 0x00
    long long n08;                          // 0x08
};

static __forceinline void* sub_00000001432C4C70(Object_140397860* pArg1)
{
    return &pArg1->p00[pArg1->n08];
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
namespace dbg_1432D5940 {
static __forceinline void* sub_00000001432D5940(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D5950 {
static __forceinline void* sub_00000001432D5950(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D5960 {
static __forceinline void* sub_00000001432D5960(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D5970 {
static __forceinline void* sub_00000001432D5970(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D5990 {
static __forceinline void* sub_00000001432D5990(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D59A0 {
static __forceinline void* sub_00000001432D59A0(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D59B0 {
static __forceinline void* sub_00000001432D59B0(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D59C0 {
static __forceinline void* sub_00000001432D59C0(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D59D0 {
static __forceinline void* sub_00000001432D59D0(void* pValue)
{
    return pValue;
}

}
namespace dbg_1432D59E0 {
static __forceinline void* sub_00000001432D59E0(void* pValue)
{
    return pValue;
}

}
extern "C" __declspec(dllimport) void __stdcall GetClientRect(void*, void*);
struct Object_14327DCC0;
struct Object_14327DCC0_1;
namespace pm_dxgi { struct SwapChain; }
struct Object_1432D3A50_4;
struct Object_1432CFE00;
struct Object_1432CFE00_1;
struct Object_1432CFE00_2;
struct Object_1432CFE00_3;
struct Object_1432CFE00_4;
struct Object_1432CFE00_5;
struct Object_1432CFE00
{
    char _unk0x00[0x28];
    unsigned char n28;                      // 0x28
    char _unk0x29[0x17];
    unsigned char n40;                      // 0x40
    char _unk0x41[0x7];
    void* p48;                              // 0x48
    void* p50;                              // 0x50
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    int n78;                                // 0x78
    int n7C;                                // 0x7C
    char _unk0x80[0x10];
    void* p90;                              // 0x90
    void* p98;                              // 0x98
};
struct Object_1432CFE00_1
{
    void* p00;                              // 0x00
    unsigned char n08;                      // 0x08
};
struct Object_1432CFE00_2
{
    char _unk0x00[0x38];
    unsigned char n40;                      // 0x40
    char _unk0x41[0xA7];
    void* pE8;                              // 0xE8
    void* pF0;                              // 0xF0
    void* pF8;                              // 0xF8
    void* p100;                             // 0x100
};
struct Object_1432CFE00_3
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    char _unk0x10[0x28];
    unsigned char n38;                      // 0x38
    char _unk0x39[0x3];
    int n3C;                                // 0x3C
    unsigned char n40;                      // 0x40
    char _unk0x41[0x13];
    unsigned char n54;                      // 0x54
};
struct Object_1432CFE00_4
{
    char aData[0x10];
};
struct Status_1409A5D60
{
    unsigned char n00;
    void* p08[5];
};
struct Object_1432CFE00_5
{
    void* p00;                              // 0x00
};
struct Interface_1432CFE00
{
    virtual void vf0(void*, void*);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual int vf13();
};
struct Interface_1432CFE00_1
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};
struct Interface_1432CFE00_2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};
struct Interface_1432CFE00_3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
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
    virtual int vf26(void*, void*, void*);
};
struct Interface_1432CFE00_4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};
struct Interface_1432CFE00_5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};
struct Interface_1432CFE00_6
{
    virtual void vf0(void*, void*);
    virtual void vf1();
    virtual void vf2();
};
struct Interface_1432CFE00_7
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};
struct Interface_1432CFE00_8
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};
struct Interface_1432CFE00_9
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};
struct Interface_1432CFE00_10
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual int vf11(void*, int);
};

extern char g_0000000141676368[];   // 0x0000000141676368
extern char g_00000001416763F8[];   // 0x00000001416763F8
extern char g_00000001416763D0[];   // 0x00000001416763D0
extern char g_0000000141676388[];   // 0x0000000141676388
extern char g_0000000141676518[];   // 0x0000000141676518
extern char g_0000000141676428[];   // 0x0000000141676428
extern char g_0000000141676338[];   // 0x0000000141676338
extern char g_0000000141676418[];   // 0x0000000141676418
extern char g_0000000141676438[];   // 0x0000000141676438
extern char g_00000001416764D8[];   // 0x00000001416764D8
void* sub_00000001409A2A10(Object_14327DCC0*, Object_14327DCC0_1*, unsigned char, void*, void*, void*, ...);   // 0x00000001409A2A10
// iblis: differs the parameters the caller really passes, and types of this unit
static __forceinline void* sub_00000001432C4B90(void* a0) { return (void*)(unsigned long long)dbg_1432C4B90::sub_00000001432C4B90((char*)a0); }
static __forceinline void* sub_00000001432C4C70(void* a0) { return (void*)dbg_1432C4C70::sub_00000001432C4C70((dbg_1432C4C70::Object_140397860*)a0); }
struct Device_1409A84E0;
struct Window_1409A8840;
struct HdrInfo_1409A8840;
void sub_00000001409A8840(Device_1409A84E0*, Window_1409A8840*, HdrInfo_1409A8840*);   // 0x00000001409A8840
static __forceinline void Call_sub_00000001409A8840(void* a0, pm_dxgi::SwapChain* a1, Object_1432D3A50_4* a2) { sub_00000001409A8840((Device_1409A84E0*)a0, (Window_1409A8840*)a1, (HdrInfo_1409A8840*)a2); }
static __forceinline void* D2Value140ABE9B0Strc(void* a0, int a1) { return (void*)dbg_1432D3CE0::D2Value140ABE9B0Strc((void*)a0, a1); }
static __forceinline void* sub_00000001432D5940(void* a0) { return (void*)dbg_1432D5940::sub_00000001432D5940((void*)a0); }
static __forceinline void* sub_00000001432D5950(void* a0) { return (void*)dbg_1432D5950::sub_00000001432D5950((void*)a0); }
static __forceinline void* sub_00000001432D5960(void* a0) { return (void*)dbg_1432D5960::sub_00000001432D5960((void*)a0); }
static __forceinline void* sub_00000001432D5970(void* a0) { return (void*)dbg_1432D5970::sub_00000001432D5970((void*)a0); }
static __forceinline void* sub_00000001432D5990(void* a0) { return (void*)dbg_1432D5990::sub_00000001432D5990((void*)a0); }
static __forceinline void* sub_00000001432D59A0(void* a0) { return (void*)dbg_1432D59A0::sub_00000001432D59A0((void*)a0); }
static __forceinline void* sub_00000001432D59B0(void* a0) { return (void*)dbg_1432D59B0::sub_00000001432D59B0((void*)a0); }
static __forceinline void* sub_00000001432D59C0(void* a0) { return (void*)dbg_1432D59C0::sub_00000001432D59C0((void*)a0); }
static __forceinline void* sub_00000001432D59D0(void* a0) { return (void*)dbg_1432D59D0::sub_00000001432D59D0((void*)a0); }
static __forceinline void* sub_00000001432D59E0(void* a0) { return (void*)dbg_1432D59E0::sub_00000001432D59E0((void*)a0); }
extern "C" void* memcpy(void*, const void*, unsigned long long);
extern "C" int memcmp(const void*, const void*, unsigned long long);

// 0x00000001409A5D60
unsigned char sub_00000001409A5D60(Object_1432CFE00* pArg1, Object_1432CFE00_3* pArg2)
{
    if (!((Interface_1432CFE00*)pArg1->p48)->vf13())
    {
        pArg1->n40 = 0;
        void* pLocal1 = 0;
        if ((pArg1->p98 ? ((int (*)(int, void*, void*))pArg1->p98)(pArg1->n7C, g_0000000141676368, sub_00000001432D5990(&pLocal1)) : ((int (*)(void*, void*))pArg1->p90)(g_0000000141676368, sub_00000001432D5990(&pLocal1))) >= 0)
        {
            if (pArg1->p48)
            {
                ((Interface_1432CFE00*)pArg1->p48)->vf2();
                pArg1->p48 = 0;
            }
            if (pArg1->p50)
            {
                ((Interface_1432CFE00_1*)pArg1->p50)->vf2();
                pArg1->p50 = 0;
            }
            if (pArg1->p58)
            {
                ((Interface_1432CFE00_2*)pArg1->p58)->vf2();
                pArg1->p58 = 0;
            }
            if (pArg1->p60)
            {
                ((Interface_1432CFE00_3*)pArg1->p60)->vf2();
                pArg1->p60 = 0;
            }
            if (pArg1->p68)
            {
                ((Interface_1432CFE00_4*)pArg1->p68)->vf2();
                pArg1->p68 = 0;
            }
            if (pArg1->p70)
            {
                ((Interface_1432CFE00_5*)pArg1->p70)->vf2();
                pArg1->p70 = 0;
            }
            pArg1->p48 = pLocal1;
            ((Interface_1432CFE00*)pArg1->p48)->vf0(g_00000001416763F8, sub_00000001432D59A0(&pArg1->p50));
            ((Interface_1432CFE00*)pArg1->p48)->vf0(g_00000001416763D0, sub_00000001432D59B0(&pArg1->p58));
            ((Interface_1432CFE00*)pArg1->p48)->vf0(g_0000000141676388, sub_00000001432D59C0(&pArg1->p60));
            ((Interface_1432CFE00*)pArg1->p48)->vf0(g_0000000141676518, sub_00000001432D59D0(&pArg1->p68));
            ((Interface_1432CFE00*)pArg1->p48)->vf0(g_0000000141676428, sub_00000001432D59E0(&pArg1->p70));
            ++pArg1->n78;
            if (pArg1->p60)
            {
                void* pLocal2 = &pArg1->n28;
                Object_1432CFE00_1* pLocal3 = (Object_1432CFE00_1*)sub_00000001432C4B90(pLocal2);
                void* pLocal4 = sub_00000001432C4C70(pLocal2);
                for (; pLocal3 != pLocal4; pLocal3 = (Object_1432CFE00_1*)(&pLocal3->n08))
                {
                    Object_1432CFE00_2* pLocal5 = (Object_1432CFE00_2*)pLocal3->p00;
                    void* pLocal6;
                    memcpy(&pLocal6, &pLocal5->n40, 8);
                    void* pLocal7;
                    if (((Interface_1432CFE00_3*)pArg1->p60)->vf26(pLocal6, g_0000000141676338, sub_00000001432D5940(&pLocal7)) >= 0)
                    {
                        if (pLocal5->pE8)
                        {
                            ((Interface_1432CFE00_6*)pLocal5->pE8)->vf2();
                            pLocal5->pE8 = 0;
                        }
                        if (pLocal5->pF0)
                        {
                            ((Interface_1432CFE00_7*)pLocal5->pF0)->vf2();
                            pLocal5->pF0 = 0;
                        }
                        if (pLocal5->pF8)
                        {
                            ((Interface_1432CFE00_8*)pLocal5->pF8)->vf2();
                            pLocal5->pF8 = 0;
                        }
                        if (pLocal5->p100)
                        {
                            ((Interface_1432CFE00_9*)pLocal5->p100)->vf2();
                            pLocal5->p100 = 0;
                        }
                        void* pView = pLocal7;
                        pLocal5->pE8 = pView;
                        ((Interface_1432CFE00_6*)pView)->vf0(g_0000000141676418, sub_00000001432D5950(&pLocal5->pF0));
                        ((Interface_1432CFE00_6*)pLocal5->pE8)->vf0(g_0000000141676438, sub_00000001432D5960(&pLocal5->pF8));
                        ((Interface_1432CFE00_6*)pLocal5->pE8)->vf0(g_00000001416764D8, sub_00000001432D5970(&pLocal5->p100));
                    }
                }
            }
        }
    }
    Object_1432CFE00_4 tLocal8;
    Status_1409A5D60 tLocal9;
    GetClientRect(pArg2->p08, &tLocal8);
    if (pArg2->n3C != pArg1->n78 || memcmp(&pArg2->n40, &tLocal8, 16))
    {
        Call_sub_00000001409A8840(pArg1, (pm_dxgi::SwapChain*)pArg2, (Object_1432D3A50_4*)(&tLocal9));
        if (tLocal9.n00 != pArg2->n54)
        {
            return 2;
        }
    }
    void* pLocal9 = pArg2->p00;
    int nLocal10 = 0;
    int nLocal11 = ((Interface_1432CFE00_10*)pLocal9)->vf11(&nLocal10, 0);
    if (nLocal11 < 0)
    {
        void* pLocal13;
        void* pLocal12;
        sub_00000001409A2A10((Object_14327DCC0*)pArg1, (Object_14327DCC0_1*)(&pLocal12), 2, (void*)"pm_dxgi::Instance::GetStatus", ((Object_1432CFE00_5*)D2Value140ABE9B0Strc(&pLocal13, nLocal11))->p00, (void*)"GetFullscreenState Failed");
    }
    if ((nLocal10 != 0) != pArg2->n38)
    {
        return 2;
    }
    return 0;
}
