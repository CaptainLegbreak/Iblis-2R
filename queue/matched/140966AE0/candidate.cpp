// iblis: lang:c


typedef void* (*Fn_1431FCE20)(void*, int);
typedef struct Object_1431FCE20 Object_1431FCE20;
struct Object_1431FCE20;
struct Object_1431FCE20
{
    char _unk0x00[0x8];
    Fn_1431FCE20 p08;                       // 0x08
};
static __forceinline void* sub_00000001431FCE20(Object_1431FCE20* pArg1, int nArg2, int* pArg3)
{
    int nLocal1 = 0;
    void* pLocal2 = ((void*)0);
    if (nArg2 > 0)
    {
        pLocal2 = pArg1->p08(pArg1, nArg2);
        if (!pLocal2)
            nLocal1 = 64;
    }
    else if (nArg2 < 0)
        nLocal1 = 6;
    *pArg3 = nLocal1;
    return pLocal2;
}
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
typedef struct Object_143201610 Object_143201610;
struct Object_143201610
{
    void* p00;                          // 0x00
    unsigned int n08;                   // 0x08
    unsigned int n0C;                   // 0x0C
    char _unk0x10[0x10];
    void* p20;                          // 0x20
    char _unk0x28[0x8];
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    void* p40;                          // 0x40
};
// 0x0000000140966AE0
int sub_0000000140966AE0(Object_143201610* pArg1, unsigned int nArg2)
{
    int nLocal1 = 0;
    if (pArg1->p20)
    {
        void* pLocal2 = pArg1->p30;
        if (nArg2 > pArg1->n08)
        {
            nLocal1 = 85;
            goto L_32017AD;
        }
        pArg1->p00 = sub_00000001431FCE20((Object_1431FCE20*)pLocal2, nArg2, &nLocal1);
        if (nLocal1)
        {
            goto L_32017AD;
        }
        unsigned int nLocal3 = ((int (*)(void*, int, void*, int))pArg1->p20)(pArg1, pArg1->n0C, pArg1->p00, nArg2);
        if (nLocal3 < nArg2)
        {
                sub_00000001431FD090((Object_1431FD090*)pLocal2, pArg1->p00);
                pArg1->p00 = 0;
            nLocal1 = 85;
        }
        pArg1->p38 = pArg1->p00;
        pArg1->p40 = (char*)pArg1->p38 + nArg2;
        pArg1->n0C += nLocal3;
    }
    else
    {
        if (pArg1->n0C >= pArg1->n08 || pArg1->n08 - pArg1->n0C < nArg2)
        {
            nLocal1 = 85;
        }
        else
        {
            pArg1->p38 = (char*)pArg1->p00 + pArg1->n0C;
            pArg1->p40 = (char*)pArg1->p38 + nArg2;
            pArg1->n0C += nArg2;
        }
    }
L_32017AD:;
    return nLocal1;
}
