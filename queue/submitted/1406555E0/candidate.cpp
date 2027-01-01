// The Debug build's source for this function (Iblis-2R-Debug 0x1416A5970) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_14051D480 {
struct Object_140E9D400;
struct Object_140E9D400
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void sub_000000014051D480(Object_140E9D400* pArg1)
{
    pArg1->n08 = 0;
}

}
namespace dbg_1406ADEF0 {
static __forceinline void* sub_00000001406ADEF0(void* pValue)
{
    return pValue;
}

}
namespace dbg_140335550 {
static __forceinline void* sub_0000000140335550(void* pUnused0, void* pValue)
{
    return pValue;
}

}
namespace dbg_1406ADF30 {
static __forceinline void* sub_00000001406ADF30(void* pValue)
{
    return pValue;
}

}
namespace dbg_1406AE6B0 {
struct Object_1406AE6B0;
struct Object_1406AE6B0_1;
struct Object_1406AE6B0_2;
struct Object_1406AE6B0_3;
struct Object_1406AE6B0
{
    unsigned char n00;                  // 0x00
    char _unk0x01[0x7];
    unsigned char n08;                  // 0x08
};
struct Object_1406AE6B0_1
{
    void* p00;                          // 0x00
};
struct Object_1406AE6B0_2
{
    void* p00;                          // 0x00
};
struct Object_1406AE6B0_3
{
    long long _unk0x00[1];
};

static __forceinline void* sub_0000000140335550(void* a0, void* a1) { return (void*)dbg_140335550::sub_0000000140335550((void*)a0, (void*)a1); }
static __forceinline void* sub_00000001406ADF30(void* a0) { return (void*)dbg_1406ADF30::sub_00000001406ADF30((void*)a0); }

static __forceinline void* sub_00000001406AE6B0(Object_1406AE6B0* pArg1, void* pArg2)
{
    pArg1->n08 = 1;
    Object_1406AE6B0_1* pLocal1 = (Object_1406AE6B0_1*)sub_0000000140335550((void*)8, &pArg1->n00);
    *(Object_1406AE6B0_3*)&pLocal1->p00 = *(Object_1406AE6B0_3*)&((Object_1406AE6B0_2*)sub_00000001406ADF30(pArg2))->p00;
    return pArg1;
}

}
namespace dbg_1405186A0 {
struct UNIT;

static __forceinline UNIT* sub_000000014051D480(UNIT* a0) { dbg_14051D480::sub_000000014051D480((dbg_14051D480::Object_140E9D400*)a0); return (UNIT*)0; }

static __forceinline UNIT* sub_00000001405186A0(UNIT* pUnit)
{
    return sub_000000014051D480(pUnit);
}

}
namespace dbg_1406ACFD0 {
static __forceinline void* sub_00000001406ACFD0(void* pValue)
{
    return pValue;
}

}
namespace dbg_1406ADFC0 {
struct Object_140504060;
struct Object_140504060_1;
struct Object_140504060_2;
struct Object_140504060_3;
struct Object_140504060
{
    void* p00;                          // 0x00
};
struct Object_140504060_1
{
    void* p00;                          // 0x00
};
struct Object_140504060_2
{
    void* _unk0x00[1];
};
struct Object_140504060_3
{
    void* p00;                          // 0x00
};

static __forceinline void* sub_00000001406ACFD0(void* a0) { return (void*)dbg_1406ACFD0::sub_00000001406ACFD0((void*)a0); }

static __forceinline void sub_00000001406ADFC0(Object_140504060_1* pArg1, Object_140504060_3* pArg2)
{
    void* pLocal1 = ((Object_140504060*)sub_00000001406ACFD0(pArg1))->p00;
    *(Object_140504060_2*)&pArg1->p00 = *(Object_140504060_2*)&((Object_140504060*)sub_00000001406ACFD0(pArg2))->p00;
    *(Object_140504060_2*)&pArg2->p00 = *(Object_140504060_2*)&((Object_140504060*)sub_00000001406ACFD0(&pLocal1))->p00;
}

}
namespace dbg_1406B3720 {
struct Object_1405626A0;
struct Object_1405626A0_1;
struct Object_1405626A0_2;
struct Object_1405626A0_3;
struct Object_1405626A0_3
{
    char _unk0x00[0x8];
};
struct Object_1405626A0_2
{
    char _unk0x00[0x8];
};
struct Object_1405626A0_1
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};
struct Object_1405626A0
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_0000000140335550(void* a0, void* a1) { return (void*)dbg_140335550::sub_0000000140335550((void*)a0, (void*)a1); }
static __forceinline void* sub_00000001406ADF30(void* a0) { return (void*)dbg_1406ADF30::sub_00000001406ADF30((void*)a0); }
static __forceinline void sub_00000001406ADFC0(void* a0, void* a1) { dbg_1406ADFC0::sub_00000001406ADFC0((dbg_1406ADFC0::Object_140504060_1*)a0, (dbg_1406ADFC0::Object_140504060_3*)a1); }
static __forceinline void sub_000000014051D480(void* a0) { dbg_14051D480::sub_000000014051D480((dbg_14051D480::Object_140E9D400*)a0); }

static __forceinline void sub_00000001406B3720(Object_1405626A0* pArg1, Object_1405626A0_1* pArg2)
{
    Object_1405626A0* pLocal1 = pArg1;
    struct W_pLocal2_4 { Object_1405626A0_1* v; }; W_pLocal2_4 w_pLocal2; w_pLocal2.v = pArg2; Object_1405626A0_1* pLocal2 = w_pLocal2.v;
    if (pArg1->n08 && pArg2->n08)
    {
        sub_00000001406ADFC0(pLocal1, pLocal2);
        return;
    }
    if (pArg1->n08)
    {
        Object_1405626A0_2* pLocal3 = (Object_1405626A0_2*)sub_0000000140335550((void*)8, pLocal2);
        *pLocal3 = *(Object_1405626A0_2*)sub_00000001406ADF30(pLocal1);
        pArg2->n08 = 1;
        sub_000000014051D480(pArg1);
        return;
    }
    if (pArg2->n08)
    {
        Object_1405626A0_3* pLocal4 = (Object_1405626A0_3*)sub_0000000140335550((void*)8, pLocal1);
        *pLocal4 = *(Object_1405626A0_3*)sub_00000001406ADF30(pLocal2);
        pArg1->n08 = 1;
        sub_000000014051D480(pArg2);
    }
}

}
namespace dbg_1406AC8E0 {
struct Object_140379F60;
struct Object_140379F60
{
    char _unk0x00[0x10];
};

static __forceinline void* sub_00000001406ADEF0(void* a0) { return (void*)dbg_1406ADEF0::sub_00000001406ADEF0((void*)a0); }
static __forceinline void* sub_00000001406AE6B0(void* a0, void* a1) { return (void*)dbg_1406AE6B0::sub_00000001406AE6B0((dbg_1406AE6B0::Object_1406AE6B0*)a0, (void*)a1); }
static __forceinline void sub_00000001405186A0(void* a0) { dbg_1405186A0::sub_00000001405186A0((dbg_1405186A0::UNIT*)a0); }
static __forceinline void sub_00000001406B3720(void* a0, void* a1) { dbg_1406B3720::sub_00000001406B3720((dbg_1406B3720::Object_1405626A0*)a0, (dbg_1406B3720::Object_1405626A0_1*)a1); }

static __forceinline void* sub_00000001406AC8E0(void* pArg1, void* pArg2)
{
    Object_140379F60 tLocal1;
    void* pLocal2 = sub_00000001406AE6B0(&tLocal1, sub_00000001406ADEF0(pArg2));
    sub_00000001406B3720(pLocal2, pArg1);
    sub_00000001405186A0(&tLocal1);
    return pArg1;
}

}
namespace dbg_143794D30 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* pCount);

static __forceinline long long sub_0000000143794D30()
{
    long long nCount;
    QueryPerformanceCounter(&nCount);
    return nCount;
}

}
namespace dbg_143794D50 {
typedef unsigned long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860
// iblis: differs the debug build's source gives it this type

static __forceinline unsigned long long sub_0000000143794D50()
{
    return g_0000000141C2D860();
}

}
namespace dbg_143794D70 {
static __forceinline unsigned long long sub_0000000143794D50() { return dbg_143794D50::sub_0000000143794D50(); }

static __forceinline void* bcPerfTicksToNanoseconds(unsigned long long x)
{
    const unsigned long long nFrequency = sub_0000000143794D50();
    const unsigned long long nWhole = x / nFrequency;
    const unsigned long long nPart = x % nFrequency;
    return (void*)(nWhole * 1000000000 + nPart * 1000000000 / nFrequency);
}

}
namespace dbg_143794D00 {
static __forceinline unsigned long long sub_0000000143794D30() { return (unsigned long long)dbg_143794D30::sub_0000000143794D30(); }
static __forceinline void* bcPerfTicksToNanoseconds(void* a0) { return (void*)dbg_143794D70::bcPerfTicksToNanoseconds((unsigned long long)(unsigned long long)a0); }

static __forceinline void* sub_0000000143794D00()
{
    void* pLocal1 = bcPerfTicksToNanoseconds((void*)sub_0000000143794D30());
    return pLocal1;
}

}
struct Object_1416A5970;
struct Object_1416A5970_1;
struct Object_1416A5970_1
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9(bool);
    virtual void Slot10(bool);
};
struct Object_1416A5970
{
    char _unk0x00[0xA8];
    unsigned char nA8;                      // 0xA8
    char _unk0xA9[0x287];
    Object_1416A5970_1 t430;                // 0x430
};

static __forceinline void sub_000000014051D480(void* a0) { dbg_14051D480::sub_000000014051D480((dbg_14051D480::Object_140E9D400*)a0); }
static __forceinline void sub_00000001406AC8E0(void* a0, void* a1) { dbg_1406AC8E0::sub_00000001406AC8E0((void*)a0, (void*)a1); }
static __forceinline unsigned long long TIME_GetNanoseconds() { return (unsigned long long)(unsigned long long)dbg_143794D00::sub_0000000143794D00(); }

// 0x00000001406555E0
void sub_00000001406555E0(Object_1416A5970* pArg1, unsigned char nArg2)
{
    (&pArg1->t430)->Slot9(*(bool*)&nArg2);
    (&pArg1->t430)->Slot10(*(bool*)&nArg2);
    if (nArg2)
    {
        void* pLocal1 = (void*)TIME_GetNanoseconds();
        sub_00000001406AC8E0(&pArg1->nA8, &pLocal1);
        return;
    }
    sub_000000014051D480(&pArg1->nA8);
}
