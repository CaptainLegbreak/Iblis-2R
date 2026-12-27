// The Debug build's source for this function (Iblis-2R-Debug 0x143674A00) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143685C90 {
struct Object_143685C90;
struct Object_143685C90_1;
struct Object_143685C90
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
    char _unk0x08[0x10];
};
struct Object_143685C90_1
{
    char _unk0x00[0x1F0];
    void* ap1F0[1];                         // 0x1F0
    char _unk0x1F8[0x80];
    Object_143685C90 at278[1];              // 0x278
};

static __forceinline int sub_0000000143685C90(Object_143685C90_1* pArg1, void** pArg2)
{
    Object_143685C90* pLocal1 = &pArg1->at278[0];
    if (pLocal1->n04 == 3)
    {
        pArg2[0] = pArg1->ap1F0[0];
        return 0x10000;
    }
    if (pLocal1->n04 == 2)
    {
        pArg2[0] = pArg1->ap1F0[0];
        return 1;
    }
    return 0;
}

}
namespace dbg_1436BA240 {
struct Object_1436BA240;
struct Object_1436BA240
{
    char _unk0x00[0x8];
    int n08;                            // 0x08
    char _unk0x0C[0x1E4];
    long long a1F0[1];
};

static __forceinline int sub_00000001436BA240(Object_1436BA240* pArg1, void* pArg2, int nArg3)
{
    int nLocal1 = 0;
    ((long long*)pArg2)[0] = pArg1->a1F0[nArg3];
    switch (pArg1->n08)
    {
    case 4:
    case 8:
    case 10:
    case 15:
    case 16:
    {
        nLocal1 = 1;
        break;
    }
    default:
    {
        nLocal1 = 0x10000;
    }
    }
    return nLocal1;
}

}
namespace dbg_143674740 {
struct Object_143674740;
struct Object_143674740
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
    char _unk0x0C[0x138];
    int n144;                               // 0x144
    char _unk0x148[0xB8];
    void* ap200[1];                         // 0x200
    char _unk0x208[0x19A];
    unsigned char an3A2[1];                 // 0x3A2
};

static __forceinline int sub_0000000143685C90(void* a0, void* a1) { return dbg_143685C90::sub_0000000143685C90((dbg_143685C90::Object_143685C90_1*)a0, (void**)a1); }
static __forceinline int sub_00000001436BA240(void* a0, void* a1, int a2) { return dbg_1436BA240::sub_00000001436BA240((dbg_1436BA240::Object_1436BA240*)a0, (void*)a1, a2); }

static __forceinline int sub_0000000143674740(Object_143674740* pArg1, void** pArg2)
{
    int nLocal1 = 0;
    int nLocal2 = 0;
    if (pArg1->n144 == 2 && !pArg1->an3A2[0])
        return sub_0000000143685C90(pArg1, pArg2);
    if (pArg1->n08 >= 1 && pArg1->n08 < 17)
        return sub_00000001436BA240(pArg1, pArg2, 0);
    for (int nLocal3 = 0; nLocal3 < 2; ++nLocal3)
    {
        if (pArg1->ap200[nLocal3] != (void*)-1)
        {
            pArg2[nLocal1] = pArg1->ap200[nLocal3];
            nLocal2 |= 1 << nLocal1 + 16;
            ++nLocal1;
        }
    }
    return nLocal2;
}

}
namespace dbg_143674860 {
struct Object_143674860;
struct Object_143674860
{
    char _unk0x00[0x1F0];
    void* ap1F0[1];                         // 0x1F0
    char _unk0x1F8[0x5C8];
    void* p7C0;                             // 0x7C0
};

static __forceinline int sub_0000000143674860(Object_143674860* pArg1, void** pArg2)
{
    pArg2[0] = pArg1->ap1F0[0];
    if (pArg1->p7C0)
        return 1;
    return 0x10000;
}

}
namespace dbg_1436748C0 {
typedef int (*Fn_1436748C0)(void*, void*, void*);
struct Object_1436748C0;
struct Object_1436748C0_1;
struct Object_1436748C0_1
{
    char _unk0x00[0x50];
    Fn_1436748C0 p50;                       // 0x50
};
struct Object_1436748C0
{
    char _unk0x00[0x3E8];
    Object_1436748C0_1* p3E8;               // 0x3E8
};

static __forceinline int sub_00000001436748C0(void* pArg1, Object_1436748C0* pArg2, void* pArg3)
{
    if (pArg2 && pArg2->p3E8->p50)
        return pArg2->p3E8->p50(pArg1, pArg2, pArg3);
    return 0;
}

}
namespace dbg_143674920 {
struct Object_143674920;
struct Object_143674920_1;
struct Object_143674920
{
    char _unk0x00[0x48];
    void* p48;                          // 0x48
};
struct Object_143674920_1
{
    char _unk0x00[0x3E8];
    Object_143674920* p3E8;             // 0x3E8
};

static __forceinline int sub_0000000143674920(void* pArg1, Object_143674920_1* pArg2, void* pArg3)
{
    if (pArg2 && pArg2->p3E8->p48)
    {
        return ((int (*)(void*, void*, void*))pArg2->p3E8->p48)(pArg1, pArg2, pArg3);
    }
    return 0;
}

}
namespace dbg_143674980 {
typedef int (*Fn_143674980)(void*, void*, void*);
struct Object_143674980;
struct Object_143674980_1;
struct Object_143674980_1
{
    char _unk0x00[0x40];
    Fn_143674980 p40;                       // 0x40
};
struct Object_143674980
{
    char _unk0x00[0x1F0];
    void* ap1F0[1];                         // 0x1F0
    char _unk0x1F8[0x1F0];
    Object_143674980_1* p3E8;               // 0x3E8
};

static __forceinline int sub_0000000143674980(void* pArg1, Object_143674980* pArg2, void** pArg3)
{
    if (pArg2->p3E8->p40)
        return pArg2->p3E8->p40(pArg1, pArg2, pArg3);
    pArg3[0] = pArg2->ap1F0[0];
    return 0x10001;
}

}
namespace dbg_1436A4FC0 {
typedef int (*Fn_1436A4FC0)(void*, void*, void*);
struct Object_1436A4FC0;
struct Object_1436A4FC0_1;
struct Object_1436A4FC0_2;
struct Object_1436A4FC0_2
{
    char _unk0x00[0x164];
    int n164;                               // 0x164
};
struct Object_1436A4FC0_1
{
    char _unk0x00[0x58];
    Fn_1436A4FC0 p58;                       // 0x58
};
struct Object_1436A4FC0
{
    char _unk0x00[0x3E8];
    Object_1436A4FC0_1* p3E8;               // 0x3E8
    char _unk0x3F0[0x18];
    void* p408;                             // 0x408
    void* p410;                             // 0x410
};

static __forceinline int sub_00000001436A4FC0(Object_1436A4FC0_2* pArg1, Object_1436A4FC0* pArg2, void** pArg3)
{
    int nLocal1 = 0;
    unsigned int nLocal2 = 0;
    if (pArg2->p3E8->p58)
        return pArg2->p3E8->p58(pArg1, pArg2, pArg3);
    if ((pArg1->n164 & 0x15) == 1)
    {
        do
        {
        } while (0);
        nLocal1 |= 1 << nLocal2;
        pArg3[(unsigned long long)nLocal2] = pArg2->p408;
    }
    if ((pArg1->n164 & 0x2A) == 2)
    {
        if (pArg2->p408 != pArg2->p410 || nLocal1 == 0)
        {
            if (nLocal1 != 0)
                ++nLocal2;
            do
            {
            } while (0);
            pArg3[(unsigned long long)nLocal2] = pArg2->p410;
        }
        nLocal1 |= 1 << nLocal2 + 16;
    }
    return nLocal1;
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
        tLocal1.n00 = nLocal3 / 1000;
        tLocal1.n08 = nLocal3 % 1000 * 1000;
    }
    *pArg1 = tLocal1;
    return pArg1;
}

}
namespace dbg_1436A85E0 {
struct Object_1436A85E0;
struct Object_1436A85E0_1;
struct Object_1436A85E0
{
    void* p00;                          // 0x00
    int n08;                            // 0x08
};
struct Object_1436A85E0_1
{
    void* p00;                          // 0x00
    int n08;                            // 0x08
};

static __forceinline void* sub_00000001436A85E0(Object_1436A85E0* pArg1, Object_1436A85E0_1* pArg2)
{
    void* pLocal1 = (void*)((char*)pArg1->p00 - (char*)pArg2->p00);
    if ((long long)pLocal1 >= 0x20C49BA5E353F7LL)
    {
        return (void*)0x7FFFFFFFFFFFFFFFULL;
    }
    else
    {
        if ((long long)pLocal1 <= -0x20C49BA5E353F7LL)
        {
            return (void*)0x8000000000000000ULL;
        }
    }
    return (void*)((long long)pLocal1 * 1000 + (long long)((pArg1->n08 - pArg2->n08) / 1000));
}

}
namespace dbg_14367D6A0 {
struct Object_14367D6A0;
struct Object_14367D6A0_1;
struct Object_1436A8500;
struct Object_1436A85E0_Arg1;
struct Object_1436A85E0_Arg2;
struct Object_1436A85E0_Arg2
{
    char _unk0x00[0x10];
};
struct Object_1436A85E0_Arg1
{
    char _unk0x00[0x10];
};
struct Object_14367D6A0_1
{
    char _unk0x00[0x30];
    Object_14367D6A0* p30;                  // 0x30
    void* ap38[1];                          // 0x38
};
struct Object_14367D6A0
{
    char _unk0x00[0xE48];
    Object_14367D6A0_1* pE48;               // 0xE48
    void* pE50;                             // 0xE50
};
struct Object_1436A8500
{
    void* _unk0x00[2];
};

void sub_0000000140B00530(void*, void*, int);   // 0x0000000140B00530
static __forceinline void* sub_00000001436A8500(Object_1436A8500* a0) { return (void*)dbg_1436A8500::sub_00000001436A8500((dbg_1436A8500::Object_1436A8500*)a0); }
static __forceinline void* sub_00000001436A85E0(Object_1436A85E0_Arg1 a0, Object_1436A85E0_Arg2 a1) { return (void*)dbg_1436A85E0::sub_00000001436A85E0((dbg_1436A85E0::Object_1436A85E0*)&a0, (dbg_1436A85E0::Object_1436A85E0_1*)&a1); }

static __forceinline int sub_000000014367D6A0(Object_14367D6A0* pArg1, void** pArg2)
{
    int nLocal1 = 0;
    void* pLocal2 = pArg1->pE50;
    Object_14367D6A0_1* pLocal3 = pArg1->pE48;
    if (pLocal3)
    {
        pArg2[0] = pLocal3->ap38[0];
        pLocal3->p30 = pArg1;
        nLocal1 = 1;
    }
    else
    {
        Object_1436A8500 tLocal4;
        long long nLocal5 = (long long)sub_00000001436A85E0(*(Object_1436A85E0_Arg1*)sub_00000001436A8500(&tLocal4), *(Object_1436A85E0_Arg2*)pLocal2);
        long long nLocal6;
        if (nLocal5 < 3)
            nLocal6 = 0;
        else if (nLocal5 <= 50)
            nLocal6 = nLocal5 / 3;
        else if (nLocal5 <= 250)
            nLocal6 = 50;
        else
            nLocal6 = 200;
        sub_0000000140B00530(pArg1, (void*)nLocal6, 1);
    }
    return nLocal1;
}

}
namespace dbg_1436AA7F0 {
struct Object_14367D6A0;
struct Object_1436AA7F0;
struct Object_1436AA7F0_1;
struct Object_1436AA7F0
{
    char _unk0x00[0x3BE];
    unsigned char n3BE;                 // 0x3BE
};
struct Object_1436AA7F0_1
{
    char _unk0x00[0x18];
    Object_1436AA7F0* p18;              // 0x18
};

static __forceinline int sub_000000014367D6A0(Object_14367D6A0* a0, void** a1) { return dbg_14367D6A0::sub_000000014367D6A0((dbg_14367D6A0::Object_14367D6A0*)a0, (void**)a1); }

static __forceinline int sub_00000001436AA7F0(Object_1436AA7F0_1* pArg1, void* pArg2)
{
    if (pArg1->p18->n3BE)
    {
        return 0;
    }
    return sub_000000014367D6A0((Object_14367D6A0*)pArg1, (void**)pArg2);
}

}
struct Object_143674740;
struct Object_1436A4FC0;
struct Object_1436A4FC0_2;
struct Object_143674A00;
struct Object_143674A00_1;
struct Object_143674A00
{
    char _unk0x00[0x18];
    Object_143674A00_1* p18;            // 0x18
    char _unk0x20[0x30];
    int n50;                            // 0x50
};
struct Object_143674A00_1
{
    void* p00;                          // 0x00
};

static __forceinline int sub_0000000143674740(Object_143674740* a0, void** a1) { return dbg_143674740::sub_0000000143674740((dbg_143674740::Object_143674740*)a0, (void**)a1); }
static __forceinline int sub_0000000143674860(void* a0, void* a1) { return dbg_143674860::sub_0000000143674860((dbg_143674860::Object_143674860*)a0, (void**)a1); }
static __forceinline int sub_00000001436748C0(void* a0, void* a1, void* a2) { return dbg_1436748C0::sub_00000001436748C0((void*)a0, (dbg_1436748C0::Object_1436748C0*)a1, (void*)a2); }
static __forceinline int sub_0000000143674920(void* a0, void* a1, void* a2) { return dbg_143674920::sub_0000000143674920((void*)a0, (dbg_143674920::Object_143674920_1*)a1, (void*)a2); }
static __forceinline int sub_0000000143674980(void* a0, void* a1, void* a2) { return dbg_143674980::sub_0000000143674980((void*)a0, (dbg_143674980::Object_143674980*)a1, (void**)a2); }
static __forceinline int sub_00000001436A4FC0(Object_1436A4FC0_2* a0, Object_1436A4FC0* a1, void** a2) { return dbg_1436A4FC0::sub_00000001436A4FC0((dbg_1436A4FC0::Object_1436A4FC0_2*)a0, (dbg_1436A4FC0::Object_1436A4FC0*)a1, (void**)a2); }
static __forceinline int sub_00000001436AA7F0(void* a0, void* a1) { return dbg_1436AA7F0::sub_00000001436AA7F0((dbg_1436AA7F0::Object_1436AA7F0_1*)a0, (void*)a1); }

// 0x0000000140AFD540
int sub_0000000140AFD540(Object_143674A00* pArg1, void* pArg2)
{
    void* pLocal1 = pArg1->p18;
    if (!pLocal1)
    {
        return 0;
    }
    if (pArg1->n50 > 2 && pArg1->n50 < 15)
    {
        pArg1->p18->p00 = pArg1;
    }
    switch (pArg1->n50)
    {
    default:
        return 0;
    case 3:
        return sub_00000001436AA7F0(pArg1, pArg2);
    case 6:
    case 7:
        return sub_0000000143674980(pArg1, pLocal1, pArg2);
    case 8:
    case 9:
        return sub_0000000143674920(pArg1, pLocal1, pArg2);
    case 5:
        return sub_0000000143674860(pLocal1, pArg2);
    case 4:
        return sub_0000000143674740((Object_143674740*)pLocal1, (void**)pArg2);
    case 10:
        return sub_00000001436748C0(pArg1, pLocal1, pArg2);
    case 11:
    case 12:
        return sub_00000001436A4FC0((Object_1436A4FC0_2*)pArg1, (Object_1436A4FC0*)pLocal1, (void**)pArg2);
    }
}
