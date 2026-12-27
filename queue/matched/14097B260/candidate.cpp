// iblis: lang:c
#include <stdbool.h>
#include <stddef.h>
#include <string.h>

typedef void (*Fn_1431FD090)(void*, void*);
typedef struct Object_1431FD090 Object_1431FD090;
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
typedef void* (*Fn_1431FCF50)(void*, int);
typedef void* (*Fn_1431FCF50_1)(void*, int, int, void*);
typedef struct Object_1431FD090_1 Object_1431FD090_1;
struct Object_1431FD090_1;
struct Object_1431FD090_1
{
    char _unk0x00[0x8];
    Fn_1431FCF50 p08;                       // 0x08
    char _unk0x10[0x8];
    Fn_1431FCF50_1 p18;                     // 0x18
};
static __forceinline void* sub_00000001431FCF50(Object_1431FD090_1* pArg1, int nArg2, int nArg3, int nArg4, void* pArg5, int* pArg6)
{
    int nLocal1 = 0;
    if (nArg3 < 0 || nArg4 < 0 || nArg2 < 0)
        nLocal1 = 6;
    else if (nArg4 == 0 || nArg2 == 0)
    {
        sub_00000001431FD090(pArg1, pArg5);
        pArg5 = ((void*)0);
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
typedef struct FT_MemoryRec_FT FT_MemoryRec_FT;
struct FT_MemoryRec_FT;
static __forceinline void* sub_00000001431FCF50_c2(void* a0, int a1, int a2, int a3, void* a4, void* a5) { return (void*)sub_00000001431FCF50(a0, a1, a2, a3, a4, a5); }
static __forceinline void* ft_mem_realloc(FT_MemoryRec_FT* pArg1, long nArg2, long nArg3, long nArg4, void* pArg5, int* pArg6)
{
    int nLocal1 = 0;
    pArg5 = sub_00000001431FCF50_c2(pArg1, nArg2, nArg3, nArg4, pArg5, &nLocal1);
    if (nLocal1 == 0 && nArg4 > nArg3)
        memset((void*)((long long)pArg5 + (long long)(nArg3 * nArg2)), 0, (nArg4 - nArg3) * nArg2);
    *pArg6 = nLocal1;
    return pArg5;
}
static __forceinline int sub_00000001432013E0(char* pThis)
{
    return *(int*)(pThis + 12);
}
typedef struct Object_143201400 Object_143201400;
struct Object_143201400;
struct Object_143201400
{
    char _unk0x00[0xC];
    int n0C;                                // 0x0C
};
int sub_0000000140966A60(void*, unsigned int, void*, int);   // 0x0000000140966A60
// iblis: differs the parameters the caller really passes, and types of this unit
static __forceinline int sub_0000000143201400(Object_143201400* pArg1, void* pArg2, int nArg3)
{
    return sub_0000000140966A60(pArg1, pArg1->n0C, pArg2, nArg3);
}
typedef struct Object_1432017C0 Object_1432017C0;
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
static __forceinline void FT_Stream_ExitFrame(Object_1432017C0* pArg1)
{
    do
    {
    } while (0);
    if (pArg1->p20)
    {
        void* pLocal1 = pArg1->p30;
        do
        {
            sub_00000001431FD090((Object_1431FD090*)pLocal1, pArg1->p00);
            pArg1->p00 = 0;
        } while (0);
    }
    pArg1->p38 = 0;
    pArg1->p40 = 0;
}
typedef struct Object_143201980 Object_143201980;
struct Object_143201980;
typedef struct Object_143201980_1 Object_143201980_1;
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
    } while (0);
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
typedef struct Object_143201CD0 Object_143201CD0;
typedef struct Object_143201CD0_1 Object_143201CD0_1;
struct Object_143201CD0
{
    int n00;                            // 0x00
};
struct Object_143201CD0_1
{
    void* p00;                          // 0x00
    unsigned int n08;                   // 0x08
    unsigned int n0C;                   // 0x0C
    char _unk0x10[0x10];
    void* p20;                          // 0x20
};
static __forceinline unsigned char sub_0000000143201CD0(Object_143201CD0_1* pArg1, Object_143201CD0* pArg2)
{
    unsigned char nLocal1 = 0;
    do
    {
    } while (0);
    pArg2->n00 = 0;
    if (pArg1->p20)
    {
        if (((int (*)(void*, int, void*, int))pArg1->p20)(pArg1, pArg1->n0C, &nLocal1, 1) != 1)
        {
            goto L_3201D70;
        }
    }
    else
    {
        if (pArg1->n0C < pArg1->n08)
        {
            nLocal1 = ((unsigned char*)pArg1->p00)[pArg1->n0C];
        }
        else
        {
            goto L_3201D70;
        }
    }
    ++pArg1->n0C;
    return (unsigned char)nLocal1;
L_3201D70:;
    pArg2->n00 = 85;
    do
    {
    } while (0);
    return 0;
}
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
typedef struct Object_143201610 Object_143201610;
typedef struct Object_14326DEF0 Object_14326DEF0;
typedef struct Object_14326DEF0_1 Object_14326DEF0_1;
typedef struct Object_14326DEF0_2 Object_14326DEF0_2;
struct Object_14326DEF0
{
    char _unk0x00[0x30];
    void* p30;                          // 0x30
};
struct Object_14326DEF0_1
{
    char _unk0x00[0x174];
    unsigned short n174;                // 0x174
    char _unk0x176[0x1E2];
    unsigned char n358;                 // 0x358
};
struct Object_14326DEF0_2
{
    unsigned short n00;                 // 0x00
    unsigned short n02;                 // 0x02
    char _unk0x04[0x4];
    void* p08;                          // 0x08
    void* p10;                          // 0x10
};
static __forceinline void* sub_00000001432013E0_c3(void* a0) { return (void*)sub_00000001432013E0(a0); }
int sub_0000000140966AE0(Object_143201610*, unsigned int);   // 0x0000000140966AE0
// 0x000000014097B260
int sub_000000014097B260(Object_14326DEF0_1* pArg1, Object_14326DEF0* pArg2, unsigned int nArg3)
{
    void* pLocal1 = pArg2->p30;
    void* pLocal2 = 0;
    void* pLocal3 = 0;
    int nLocal5;
    int nLocal4 = (unsigned short)sub_0000000143201D90((Object_143201D90_1*)pArg2, (Object_143201D90*)(&nLocal5));
    if (nLocal5)
    {
    }
    else
    {
        if (nLocal4 > pArg1->n174)
        {
            nLocal5 = 3;
        }
        else
        {
            pLocal2 = ft_mem_realloc((FT_MemoryRec_FT*)pLocal1, 2, 0, nLocal4, 0, &nLocal5);
            if (nLocal5 || (nLocal5 = sub_0000000140966AE0((Object_143201610*)pArg2, nLocal4 << 1), nLocal5))
            {
            }
            else
            {
                int nLocal6 = 0;
                for (; nLocal6 < nLocal4; ++nLocal6)
                {
                    ((unsigned short*)pLocal2)[nLocal6] = sub_0000000143201980((Object_143201980*)pArg2);
                }
                FT_Stream_ExitFrame((Object_1432017C0*)pArg2);
                unsigned short nLocal7 = 0;
                int nLocal8 = 0;
                for (; nLocal8 < nLocal4; ++nLocal8)
                {
                    int nLocal9 = ((unsigned short*)pLocal2)[nLocal8];
                    if (nLocal9 >= 258 && (nLocal9 -= 257, nLocal9 > nLocal7))
                    {
                        nLocal7 = *(unsigned short*)((char*)&nLocal9 + 0);
                    }
                }
                pLocal3 = ft_mem_realloc((FT_MemoryRec_FT*)pLocal1, 8, 0, nLocal7, 0, &nLocal5);
                if (nLocal5)
                {
                }
                else
                {
                    unsigned short nLocal10 = 0;
                    for (; nLocal10 < nLocal7; ++nLocal10)
                    {
                        unsigned int nLocal11;
                        if ((unsigned int)(long long)sub_00000001432013E0_c3(pArg2) >= nArg3)
                        {
                            break;
                        }
                        else
                        {
                            do
                            {
                            } while (false);
                            nLocal11 = sub_0000000143201CD0((Object_143201CD0_1*)pArg2, (Object_143201CD0*)(&nLocal5));
                            if (nLocal5)
                            {
                                goto L_326E30B;
                            }
                        }
                        if (nLocal11 > nArg3 || (unsigned int)(long long)sub_00000001432013E0_c3(pArg2) > nArg3 - nLocal11)
                        {
                            int nLocal12 = nArg3 - (int)(long long)sub_00000001432013E0_c3(pArg2);
                            do
                            {
                            } while (false);
                            nLocal11 = nLocal12 < 0 ? 0 : (unsigned int)nLocal12;
                        }
                        ((long long*)pLocal3)[(unsigned int)nLocal10] = (long long)ft_mem_realloc((FT_MemoryRec_FT*)pLocal1, 1, 0, nLocal11 + 1, 0, &nLocal5);
                        if (nLocal5 || (nLocal5 = sub_0000000143201400((Object_143201400*)pArg2, (void*)((long long*)pLocal3)[(unsigned int)nLocal10], nLocal11), nLocal5))
                        {
                            goto L_326E30B;
                        }
                        ((unsigned char*)((void*)((long long*)pLocal3)[(unsigned int)nLocal10]))[nLocal11] = 0;
                    }
                    if (nLocal10 < nLocal7)
                    {
                        do
                        {
                        } while (false);
                        for (; nLocal10 < nLocal7; ++nLocal10)
                        {
                            ((long long*)pLocal3)[(unsigned int)nLocal10] = (long long)ft_mem_realloc((FT_MemoryRec_FT*)pLocal1, 1, 0, 1, 0, &nLocal5);
                            if (nLocal5)
                            {
                                goto L_326E30B;
                            }
                            else
                            {
                                ((unsigned char*)((void*)((long long*)pLocal3)[(unsigned int)nLocal10]))[0] = 0;
                            }
                        }
                    }
                    Object_14326DEF0_2* pLocal13 = (Object_14326DEF0_2*)(&pArg1->n358);
                    pLocal13->n00 = *(unsigned short*)((char*)&nLocal4 + 0);
                    pLocal13->n02 = nLocal7;
                    pLocal13->p08 = pLocal2;
                    pLocal13->p10 = pLocal3;
                    return 0;
L_326E30B:;
                    unsigned short nLocal14 = 0;
                    for (; nLocal14 < nLocal7; ++nLocal14)
                    {
                        do
                        {
                            sub_00000001431FD090((Object_1431FD090*)pLocal1, (void*)((long long*)pLocal3)[(unsigned int)nLocal14]);
                            ((long long*)pLocal3)[(unsigned int)nLocal14] = 0;
                        } while (false);
                    }
                }
            }
            do
            {
                sub_00000001431FD090((Object_1431FD090*)pLocal1, pLocal3);
                pLocal3 = 0;
            } while (false);
            do
            {
                sub_00000001431FD090((Object_1431FD090*)pLocal1, pLocal2);
                pLocal2 = 0;
            } while (false);
        }
    }
    return nLocal5;
}
