// The Debug build's source for this function (Iblis-2R-Debug 0x14325CEF0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include <stdbool.h>
#include <stddef.h>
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
    int nLocal1 = 0;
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
namespace dbg_143201310 {
typedef int (*Fn_143201310)(void*, int, int, int);
struct Object_143201310;
struct Object_143201310
{
    char _unk0x00[0x8];
    unsigned int n08;                       // 0x08
    unsigned int n0C;                       // 0x0C
    char _unk0x10[0x10];
    Fn_143201310 p20;                       // 0x20
};

static __forceinline int sub_0000000143201310(Object_143201310* pArg1, unsigned int nArg2)
{
    int nLocal1 = 0;
    if (pArg1->p20)
    {
        if (pArg1->p20(pArg1, nArg2, 0, 0))
        {
            do
            {
            } while (0);
            nLocal1 = 85;
        }
    }
    else if (nArg2 > pArg1->n08)
    {
        do
        {
        } while (0);
        nLocal1 = 85;
    }
    if (nLocal1 == 0)
        pArg1->n0C = nArg2;
    return nLocal1;
}

}
namespace dbg_1432013E0 {
static __forceinline int sub_00000001432013E0(char* pThis)
{
    return *(int*)(pThis + 12);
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
namespace dbg_143201D90 {
typedef struct Object_143201D90 Object_143201D90;
typedef struct Object_143201D90_1 Object_143201D90_1;
typedef struct Object_143201D90_2 Object_143201D90_2;

struct Object_143201D90
{
    int n00;                            // 0x00
};
struct Object_143201D90_1
{
    void* p00;                          // 0x00
    unsigned int n08;                   // 0x08
    unsigned int n0C;                   // 0x0C
    char _unk0x10[0x10];
    void* p20;                          // 0x20
};
struct Object_143201D90_2
{
    char _unk0x00[0x2];
    unsigned char n02;                  // 0x02
};

static __forceinline short sub_0000000143201D90(Object_143201D90_1* pArg1, Object_143201D90* pArg2)
{
    Object_143201D90_2* pLocal1 = 0;
    unsigned short nLocal2 = 0;
    do
    {
    } while (0);
    pArg2->n00 = 0;
    if (pArg1->n0C + 1 < pArg1->n08)
    {
        if (pArg1->p20)
        {
            int nLocal3;
            if (((int (*)(void*, int, void*, int))pArg1->p20)(pArg1, pArg1->n0C, &nLocal3, 2) != 2)
            {
                goto L_3201E92;
            }
            pLocal1 = (Object_143201D90_2*)(&nLocal3);
        }
        else
        {
            pLocal1 = (Object_143201D90_2*)((char*)pArg1->p00 + pArg1->n0C);
        }
        if (pLocal1)
        {
            pLocal1 = (Object_143201D90_2*)(&pLocal1->n02);
            nLocal2 = (unsigned short)(((unsigned char*)((char*)pLocal1 - 2))[0] << 8 | ((unsigned char*)((char*)pLocal1 - 2))[1]);
        }
    }
    else
    {
        goto L_3201E92;
    }
    pArg1->n0C += 2;
    return (short)nLocal2;
L_3201E92:;
    pArg2->n00 = 85;
    do
    {
    } while (0);
    return 0;
}

}
typedef struct FT_Frame_Field FT_Frame_Field;
typedef struct FT_MemoryRec_FT FT_MemoryRec_FT;
typedef struct FT_StreamRec_ FT_StreamRec_;
typedef struct Object_143201310 Object_143201310;
typedef struct Object_143201610 Object_143201610;
typedef struct Object_1432017C0 Object_1432017C0;
typedef struct Object_143201D90 Object_143201D90;
typedef struct Object_143201D90_1 Object_143201D90_1;
typedef struct Object_14325CEF0 Object_14325CEF0;
typedef struct Object_14325CEF0_1 Object_14325CEF0_1;
typedef struct Object_14325CEF0_2 Object_14325CEF0_2;
typedef struct Object_14325CEF0_3 Object_14325CEF0_3;
typedef struct Object_14325CEF0_4 Object_14325CEF0_4;
typedef struct Object_14325CEF0_5 Object_14325CEF0_5;
typedef struct Object_14325CEF0_6 Object_14325CEF0_6;
struct Object_14325CEF0
{
    char _unk0x00[0x30];
    void* p30;                          // 0x30
};
struct Object_14325CEF0_1
{
    char _unk0x00[0x1D0];
    unsigned short n1D0;                // 0x1D0
    char _unk0x1D2[0x6];
    unsigned char n1D8;                 // 0x1D8
    char _unk0x1D9[0xC7];
    void* p2A0;                         // 0x2A0
};
struct Object_14325CEF0_2
{
    unsigned short n00;                 // 0x00
    char _unk0x02[0x2];
    unsigned int n04;                   // 0x04
    int n08;                            // 0x08
    char _unk0x0C[0x4];
    void* p10;                          // 0x10
    unsigned int n18;                   // 0x18
    char _unk0x1C[0x4];
    void* p20;                          // 0x20
    void* p28;                          // 0x28
};
struct Object_14325CEF0_3
{
    unsigned char n00;                  // 0x00
    char _unk0x01[0xF];
};
struct Object_14325CEF0_4
{
    unsigned short n00;                 // 0x00
    char _unk0x02[0x2];
    unsigned int n04;                   // 0x04
    char _unk0x08[0x8];
    unsigned char n10;                  // 0x10
};
struct Object_14325CEF0_5
{
    char _unk0x00[0x4];
    unsigned short n04;                 // 0x04
    char _unk0x06[0x2];
    unsigned short n08;                 // 0x08
    char _unk0x0A[0x2];
    unsigned int n0C;                   // 0x0C
    char _unk0x10[0x8];
    unsigned char n18;                  // 0x18
};
struct Object_14325CEF0_6
{
    unsigned short n00;                 // 0x00
    char _unk0x02[0xE];
};

extern char g_000000014157DDF8[];   // 0x000000014157DDF8
extern char g_000000014157D938[];   // 0x000000014157D938
extern char g_000000014157DB88[];   // 0x000000014157DB88
static __forceinline void* ft_mem_realloc(FT_MemoryRec_FT* a0, long a1, long a2, long a3, void* a4, int* a5) { return (void*)dbg_1431FCEA0::ft_mem_realloc((dbg_1431FCEA0::FT_MemoryRec_FT*)a0, a1, a2, a3, (void*)a4, (int*)a5); }
static __forceinline int sub_0000000143201310(Object_143201310* a0, unsigned int a1) { return dbg_143201310::sub_0000000143201310((dbg_143201310::Object_143201310*)a0, (unsigned int)a1); }
static __forceinline void* FT_Stream_Pos(void* a0) { return (void*)(unsigned long long)dbg_1432013E0::sub_00000001432013E0((char*)a0); }
struct FT_StreamRec;
int sub_0000000140966AE0(FT_StreamRec*, unsigned long);   // 0x0000000140966AE0
static __forceinline int Call_sub_0000000140966AE0(Object_143201610* a0, unsigned int a1) { return (int)sub_0000000140966AE0((FT_StreamRec*)a0, (unsigned long)a1); }
static __forceinline void FT_Stream_ExitFrame(Object_1432017C0* a0) { dbg_1432017C0::FT_Stream_ExitFrame((dbg_1432017C0::Object_1432017C0*)a0); }
static __forceinline short sub_0000000143201D90(Object_143201D90_1* a0, Object_143201D90* a1) { return dbg_143201D90::sub_0000000143201D90((dbg_143201D90::Object_143201D90_1*)a0, (dbg_143201D90::Object_143201D90*)a1); }
struct FT_StreamRec_FT;
struct FT_Frame_Field_FT;
int sub_0000000140966C00(FT_StreamRec_FT*, FT_Frame_Field_FT const*, void*);   // 0x0000000140966C00
static __forceinline int Call_sub_0000000140966C00(FT_StreamRec_* a0, FT_Frame_Field const* a1, void* a2) { return (int)sub_0000000140966C00((FT_StreamRec_FT*)a0, (FT_Frame_Field_FT const*)a1, (void*)a2); }

// 0x000000014097A400
int sub_000000014097A400(Object_14325CEF0_1* pArg1, Object_14325CEF0* pArg2)
{
    void* pLocal2 = pArg2->p30;
    Object_14325CEF0_2* pLocal3 = (Object_14325CEF0_2*)(&pArg1->n1D8);
    pLocal3->p28 = pArg2;
    int nLocal4;
    int nLocal1 = ((int (*)(void*, int, void*, void*))pArg1->p2A0)(pArg1, 0x6E616D65, pArg2, &nLocal4);
    if (nLocal1)
    {
    }
    else
    {
        int nLocal5 = (int)(long long)FT_Stream_Pos(pArg2);
        nLocal1 = Call_sub_0000000140966C00((FT_StreamRec_*)pArg2, (FT_Frame_Field const*)g_000000014157DDF8, pLocal3);
        if (nLocal1)
        {
        }
        else
        {
            unsigned int nLocal6 = nLocal5 + pLocal3->n04 * 12 + 6;
            unsigned int nLocal7;
            if (nLocal6 > (nLocal7 = nLocal5 + nLocal4))
            {
                do
                {
                } while (false);
                nLocal1 = 145;
            }
            else
            {
                if (pLocal3->n00 == 1)
                {
                    nLocal1 = sub_0000000143201310((Object_143201310*)pArg2, nLocal6);
                    if (nLocal1 || (pLocal3->n18 = (unsigned short)sub_0000000143201D90((Object_143201D90_1*)pArg2, (Object_143201D90*)(&nLocal1)), nLocal1))
                    {
                        goto L_325D3B2;
                    }
                    nLocal6 = nLocal6 + pLocal3->n18 * 4 + 2;
                    pLocal3->p20 = ft_mem_realloc((FT_MemoryRec_FT*)pLocal2, 16, 0, pLocal3->n18, 0, &nLocal1);
                    if (nLocal1 || (nLocal1 = Call_sub_0000000140966AE0((Object_143201610*)pArg2, pLocal3->n18 << 2), nLocal1))
                    {
                        goto L_325D3B2;
                    }
                    Object_14325CEF0_4* pLocal8 = (Object_14325CEF0_4*)pLocal3->p20;
                    void* pLocal9 = &((Object_14325CEF0_3*)pLocal8)[pLocal3->n18].n00;
                    for (; pLocal8 < pLocal9; pLocal8 = (Object_14325CEF0_4*)(&pLocal8->n10))
                    {
                        nLocal1 = Call_sub_0000000140966C00((FT_StreamRec_*)pArg2, (FT_Frame_Field const*)g_000000014157DB88, pLocal8);
                        pLocal8->n04 = nLocal5 + pLocal3->n08 + pLocal8->n04;
                        if (pLocal8->n04 < nLocal6 || pLocal8->n00 + pLocal8->n04 > nLocal7)
                        {
                            pLocal8->n00 = 0;
                        }
                    }
                    FT_Stream_ExitFrame((Object_1432017C0*)pArg2);
                    nLocal1 = sub_0000000143201310((Object_143201310*)pArg2, nLocal5 + 6);
                }
                pLocal3->p10 = ft_mem_realloc((FT_MemoryRec_FT*)pLocal2, 24, 0, pLocal3->n04, 0, &nLocal1);
                if (nLocal1 || (nLocal1 = Call_sub_0000000140966AE0((Object_143201610*)pArg2, pLocal3->n04 * 12), nLocal1))
                {
                }
                else
                {
                    Object_14325CEF0_5* pLocal10 = (Object_14325CEF0_5*)pLocal3->p10;
                    unsigned int nLocal11 = pLocal3->n04;
                    for (; nLocal11 > 0; --nLocal11)
                    {
                        nLocal1 = Call_sub_0000000140966C00((FT_StreamRec_*)pArg2, (FT_Frame_Field const*)g_000000014157D938, pLocal10);
                        if (nLocal1)
                        {
                            continue;
                        }
                        if (pLocal10->n08 == 0)
                        {
                            continue;
                        }
                        pLocal10->n0C = nLocal5 + pLocal3->n08 + pLocal10->n0C;
                        if (pLocal10->n0C < nLocal6 || pLocal10->n08 + pLocal10->n0C > nLocal7)
                        {
                            continue;
                        }
                        if (pLocal3->n00 == 1 && (unsigned int)pLocal10->n04 >= 0x8000 && ((unsigned int)(pLocal10->n04 - 0x8000) >= pLocal3->n18 || ((Object_14325CEF0_6*)pLocal3->p20)[(unsigned int)(pLocal10->n04 - 0x8000)].n00 == 0))
                        {
                            continue;
                        }
                        pLocal10 = (Object_14325CEF0_5*)(&pLocal10->n18);
                    }
                    nLocal11 = (unsigned int)((long long)((char*)pLocal10 - (char*)pLocal3->p10) / 24);
                    pLocal3->p10 = ft_mem_realloc((FT_MemoryRec_FT*)pLocal2, 24, pLocal3->n04, nLocal11, pLocal3->p10, &nLocal1);
                    pLocal3->n04 = nLocal11;
                    FT_Stream_ExitFrame((Object_1432017C0*)pArg2);
                    pArg1->n1D0 = *(unsigned short*)((char*)pLocal3 + 4);
                }
            }
        }
    }
L_325D3B2:;
    return nLocal1;
}
