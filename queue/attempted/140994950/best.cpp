// The Debug build's source for this function (Iblis-2R-Debug 0x143219350) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
namespace dbg_1431FD090 {
typedef void (*Fn_1431FD090)(void*, void*);
struct Object_1431FD090;
struct Object_1431FD090
{
    char _unk0x00[0x10];
    Fn_1431FD090 p10;                       // 0x10
};

static __forceinline void sub_00000001431FD090(Object_1431FD090* pArg1, void* pArg2)
{
    if (pArg2)
        pArg1->p10(pArg1, pArg2);
}

}
namespace dbg_1431FCF50 {
typedef void* (*Fn_1431FCF50)(void*, int);
typedef void* (*Fn_1431FCF50_1)(void*, int, int, void*);
struct Object_1431FD090;
struct Object_1431FD090
{
    char _unk0x00[0x8];
    Fn_1431FCF50 p08;                       // 0x08
    char _unk0x10[0x8];
    Fn_1431FCF50_1 p18;                     // 0x18
};

static __forceinline void sub_00000001431FD090(Object_1431FD090* a0, void* a1) { dbg_1431FD090::sub_00000001431FD090((dbg_1431FD090::Object_1431FD090*)a0, (void*)a1); }

static __forceinline void* sub_00000001431FCF50(Object_1431FD090* pArg1, int nArg2, int nArg3, int nArg4, void* pArg5, int* pArg6)
{
    unsigned int nLocal1 = 0;
    if (nArg3 < 0 || nArg4 < 0 || nArg2 < 0)
        nLocal1 = 6;
    else if (nArg4 == 0 || nArg2 == 0)
    {
        sub_00000001431FD090(pArg1, pArg5);
        pArg5 = nullptr;
    }
    else if (nArg4 > 0x7FFFFFFF / nArg2)
        nLocal1 = 10;
    else if (nArg3 == 0)
    {
        do
        {
        } while (0);
        pArg5 = pArg1->p08(pArg1, nArg4 * nArg2);
        if (!pArg5)
            nLocal1 = 64;
    }
    else
    {
        int nLocal2 = nArg3 * nArg2;
        int nLocal3 = nArg4 * nArg2;
        void* pLocal4 = pArg1->p18(pArg1, nLocal2, nLocal3, pArg5);
        if (!pLocal4)
            nLocal1 = 64;
        else
            pArg5 = pLocal4;
    }
    *pArg6 = nLocal1;
    return pArg5;
}

}
namespace dbg_1431FCEA0 {
struct FT_MemoryRec_FT;

static __forceinline void* sub_00000001431FCF50(void* a0, int a1, int a2, int a3, void* a4, void* a5) { return (void*)dbg_1431FCF50::sub_00000001431FCF50((dbg_1431FCF50::Object_1431FD090*)a0, a1, a2, a3, (void*)a4, (int*)a5); }

static __forceinline void* ft_mem_realloc(FT_MemoryRec_FT* pArg1, long nArg2, long nArg3, long nArg4, void* pArg5, int* pArg6)
{
    int nLocal1 = 0;
    pArg5 = sub_00000001431FCF50(pArg1, nArg2, nArg3, nArg4, pArg5, &nLocal1);
    if (nLocal1 == 0 && nArg4 > nArg3)
        memset((void*)((long long)pArg5 + (long long)(nArg3 * nArg2)), 0, (nArg4 - nArg3) * nArg2);
    *pArg6 = nLocal1;
    return pArg5;
}

}
namespace dbg_1432017C0 {
struct Object_1431FD090;
struct Object_1432017C0;
struct Object_1432017C0
{
    void* p00;                          // 0x00
    char _unk0x08[0x18];
    void* p20;                          // 0x20
    char _unk0x28[0x8];
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    void* p40;                          // 0x40
};

static __forceinline void sub_00000001431FD090(Object_1431FD090* a0, void* a1) { dbg_1431FD090::sub_00000001431FD090((dbg_1431FD090::Object_1431FD090*)a0, (void*)a1); }

static __forceinline void FT_Stream_ExitFrame(Object_1432017C0* pArg1)
{
    do
    {
    } while (false);
    if (pArg1->p20)
    {
        void* pLocal1 = pArg1->p30;
        do
        {
            sub_00000001431FD090((Object_1431FD090*)pLocal1, pArg1->p00);
            pArg1->p00 = 0;
        } while (false);
    }
    pArg1->p38 = 0;
    pArg1->p40 = 0;
}

}
namespace dbg_143201980 {
struct Object_143201980;
struct Object_143201980_1;
struct Object_143201980
{
    char _unk0x00[0x38];
    void* p38;                          // 0x38
    unsigned long long n40;             // 0x40
};
struct Object_143201980_1
{
    char _unk0x00[0x1];
    unsigned char n01;                  // 0x01
    unsigned char n02;                  // 0x02
};

static __forceinline unsigned short sub_0000000143201980(Object_143201980* pArg1)
{
    do
    {
    } while (false);
    unsigned short nLocal1 = 0;
    Object_143201980_1* pLocal2 = (Object_143201980_1*)pArg1->p38;
    if (&pLocal2->n01 < (void*)pArg1->n40)
    {
        pLocal2 = (Object_143201980_1*)(&pLocal2->n02);
        nLocal1 = (unsigned short)(((unsigned char*)((char*)pLocal2 - 2))[0] << 8 | ((unsigned char*)((char*)pLocal2 - 2))[1]);
    }
    pArg1->p38 = pLocal2;
    return (unsigned short)nLocal1;
}

}
namespace dbg_143201AC0 {
struct Object_143201AC0;
struct Object_143201AC0_1;
struct Object_143201AC0
{
    char _unk0x00[0x38];
    void* p38;                          // 0x38
    unsigned long long n40;             // 0x40
};
struct Object_143201AC0_1
{
    char _unk0x00[0x3];
    unsigned char n03;                  // 0x03
    unsigned char n04;                  // 0x04
};

static __forceinline unsigned long FT_Stream_GetULong(Object_143201AC0* pArg1)
{
    do
    {
    } while (false);
    unsigned int nLocal1 = 0;
    Object_143201AC0_1* pLocal2 = (Object_143201AC0_1*)pArg1->p38;
    if (&pLocal2->n03 < (void*)pArg1->n40)
    {
        pLocal2 = (Object_143201AC0_1*)(&pLocal2->n04);
        nLocal1 = ((unsigned char*)((char*)pLocal2 - 4))[0] << 24 | ((unsigned char*)((char*)pLocal2 - 4))[1] << 16 | ((unsigned char*)((char*)pLocal2 - 4))[2] << 8 | ((unsigned char*)((char*)pLocal2 - 4))[3];
    }
    pArg1->p38 = pLocal2;
    return nLocal1;
}

}
struct FT_MemoryRec_FT;
struct FT_StreamRec_;
struct Object_1431FD090;
struct Object_1432017C0;
struct Object_143201AC0;
struct Object_143219350;
struct Object_143219350_1;
struct Object_143219350_2;
struct Object_143219350_3;
struct Object_143219350_4;
struct Object_143219350_5;
struct Object_143219350_6;
struct Object_143219350
{
    char _unk0x00[0xA0];
    void* pA0;                          // 0xA0
    char _unk0xA8[0x1F8];
    void* p2A0;                         // 0x2A0
    char _unk0x2A8[0x128];
    void* p3D0;                         // 0x3D0
};
struct Object_143219350_1
{
    char _unk0x00[0x30];
    void* p30;                          // 0x30
};
struct Object_143219350_2
{
    char _unk0x00[0x18];
    Object_143219350_3* p18;            // 0x18
    char _unk0x20[0x10];
    unsigned char n30;                  // 0x30
    char _unk0x31[0x7];
    void* p38;                          // 0x38
};
struct Object_143219350_3
{
    int n00;                            // 0x00
};
struct Object_143219350_4
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
};
struct Object_143219350_5
{
    unsigned short n00;                 // 0x00
    char _unk0x02[0x6];
    void* p08;                          // 0x08
    unsigned char n10;                  // 0x10
};
struct Object_143219350_6
{
    int n00;                            // 0x00
    int n04;                            // 0x04
};

static __forceinline void* ft_mem_realloc(FT_MemoryRec_FT* a0, long a1, long a2, long a3, void* a4, int* a5) { return (void*)dbg_1431FCEA0::ft_mem_realloc((dbg_1431FCEA0::FT_MemoryRec_FT*)a0, a1, a2, a3, (void*)a4, (int*)a5); }
static __forceinline void sub_00000001431FD090(Object_1431FD090* a0, void* a1) { dbg_1431FD090::sub_00000001431FD090((dbg_1431FD090::Object_1431FD090*)a0, (void*)a1); }
struct FT_StreamRec;
int sub_0000000140966AE0(FT_StreamRec*, unsigned long);   // 0x0000000140966AE0
static __forceinline int Call_sub_0000000140966AE0(FT_StreamRec_* a0, unsigned long a1) { return (int)sub_0000000140966AE0((FT_StreamRec*)a0, (unsigned long)a1); }
static __forceinline void FT_Stream_ExitFrame(Object_1432017C0* a0) { dbg_1432017C0::FT_Stream_ExitFrame((dbg_1432017C0::Object_1432017C0*)a0); }
static __forceinline unsigned short sub_0000000143201980(void* a0) { return (unsigned short)dbg_143201980::sub_0000000143201980((dbg_143201980::Object_143201980*)a0); }
static __forceinline unsigned long FT_Stream_GetULong(Object_143201AC0* a0) { return (unsigned long)dbg_143201AC0::FT_Stream_GetULong((dbg_143201AC0::Object_143201AC0*)a0); }

// 0x0000000140994950
void sub_0000000140994950(Object_143219350* pArg1)
{
    Object_143219350_1* pLocal1 = (Object_143219350_1*)pArg1->pA0;
    void* pLocal2 = pLocal1->p30;
    Object_143219350_2* pLocal3 = (Object_143219350_2*)pArg1->p3D0;
    int nLocal4 = 0;
    nLocal4 = nLocal4;
    do
    {
    } while (false);
    pLocal3->n30 = 1;
    unsigned int nLocal5;
    nLocal4 = ((int (*)(void*, int, void*, void*))pArg1->p2A0)(pArg1, 0x61766172, pLocal1, &nLocal5);
    if (nLocal4)
    {
        do
        {
        } while (false);
        return;
    }
    nLocal4 = Call_sub_0000000140966AE0((FT_StreamRec_*)pLocal1, nLocal5);
    if (nLocal4)
    {
    }
    else
    {
    {
        int nLocal6 = FT_Stream_GetULong((Object_143201AC0*)pLocal1);
        int nLocal7 = FT_Stream_GetULong((Object_143201AC0*)pLocal1);
        if (nLocal6 != 0x10000)
        {
            do
            {
            } while (false);
        }
        else
        {
            do
            {
            } while (false);
            if (nLocal7 != pLocal3->p18->n00)
            {
                do
                {
                } while (false);
            }
            else
            {
                pLocal3->p38 = ft_mem_realloc((FT_MemoryRec_FT*)pLocal2, 16, 0, nLocal7, 0, &nLocal4);
                if (nLocal4)
                {
                }
                else
                {
                    Object_143219350_5* pLocal8 = (Object_143219350_5*)(&((Object_143219350_4*)pLocal3->p38)[0]);
                    int nLocal9 = 0;
                    for (; nLocal9 < nLocal7; ++nLocal9, pLocal8 = (Object_143219350_5*)(&pLocal8->n10))
                    {
                        do
                        {
                        } while (false);
                        pLocal8->n00 = sub_0000000143201980(pLocal1);
                            int nLocal10;
                        if ((unsigned int)(pLocal8->n00 << 2) > nLocal5 || (pLocal8->p08 = ft_mem_realloc((FT_MemoryRec_FT*)pLocal2, 8, 0, pLocal8->n00, 0, &nLocal4), nLocal4))
                        {
                            nLocal10 = nLocal9 - 1;
                            for (; nLocal10 >= 0; --nLocal10)
                            {
                                do
                                {
                                    sub_00000001431FD090((Object_1431FD090*)pLocal2, ((Object_143219350_4*)pLocal3->p38)[nLocal10].p08);
                                    ((Object_143219350_4*)pLocal3->p38)[nLocal10].p08 = 0;
                                } while (false);
                            }
                            do
                            {
                                sub_00000001431FD090((Object_1431FD090*)pLocal2, pLocal3->p38);
                                pLocal3->p38 = 0;
                            } while (false);
                            pLocal3->p38 = 0;
                            break;
                        }
                        nLocal10 = 0;
                        for (; nLocal10 < pLocal8->n00; ++nLocal10)
                        {
                            ((Object_143219350_6*)pLocal8->p08)[nLocal10].n00 = (short)sub_0000000143201980(pLocal1) << 2;
                            ((Object_143219350_6*)pLocal8->p08)[nLocal10].n04 = (short)sub_0000000143201980(pLocal1) << 2;
                            do
                            {
                            } while (false);
                        }
                        do
                        {
                        } while (false);
                    }
                }
            }
        }
        FT_Stream_ExitFrame((Object_1432017C0*)pLocal1);
    }
    }
}
