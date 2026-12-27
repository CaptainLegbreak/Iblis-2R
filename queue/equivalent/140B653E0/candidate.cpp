// The Debug build's source for this function (Iblis-2R-Debug 0x1438061C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1438066C0 {
struct Object_1438066C0;
struct Object_1438066C0
{
    char _unk0x00[0x5C];
    unsigned int n5C;                       // 0x5C
    int n60;                                // 0x60
};

static __forceinline bool sub_00000001438066C0(Object_1438066C0* pArg1)
{
    if (pArg1->n5C < 256 && pArg1->n60 > 0)
        return false;
    else
        return true;
}

}
namespace dbg_143805950 {
struct Object_1438066C0;
struct Object_143806F20;
struct Object_143805950;
struct Object_143805950_1;
struct Object_143805950_2;
struct Object_143805950
{
    char _unk0x00[0x8];
    unsigned int n08;                   // 0x08
    char _unk0x0C[0x24];
    void* p30;                          // 0x30
};
struct Object_143805950_1
{
    Object_143805950_2* p00;            // 0x00
    int n08;                            // 0x08
    char _unk0x0C[0x4];
    unsigned int n10;                   // 0x10
    char _unk0x14[0x60];
    int n74;                            // 0x74
    int n78;                            // 0x78
};
struct Object_143805950_2
{
    char _unk0x00[0x8];
    int n08;                            // 0x08
};

static __forceinline bool sub_00000001438066C0(Object_1438066C0* a0) { return dbg_1438066C0::sub_00000001438066C0((dbg_1438066C0::Object_1438066C0*)a0); }
bool sub_0000000140B644E0(Object_143806F20*);   // 0x0000000140B644E0

static __forceinline int sub_0000000143805950(Object_143805950* pArg1, int nArg2)
{
    if (!pArg1)
    {
        return -2;
    }
    Object_143805950_1* pLocal1 = (Object_143805950_1*)pArg1->p30;
    if (!pLocal1)
    {
        return -2;
    }
    if ((void*)pLocal1->p00 != pArg1)
    {
        return -2;
    }
L_38059A8:;
    switch (pLocal1->n08)
    {
    case 1:
        return -1;
        unsigned char nLocal2;
    case 2:
    {
        if (!nArg2)
        {
            nLocal2 = (unsigned char)sub_0000000140B644E0((Object_143806F20*)pArg1);
            return nLocal2 ? 1 : -2;
        }
        else
        {
            if (nArg2 == 1)
            {
                pLocal1->n10 = pArg1->n08;
                pLocal1->n08 = 3;
                goto L_38059A8;
            }
            else
            {
                if (nArg2 == 2)
                {
                    pLocal1->n10 = pArg1->n08;
                    pLocal1->n08 = 4;
                    goto L_38059A8;
                }
                else
                {
                    return -2;
                }
            }
        }
    }
    case 3:
    {
        if (nArg2 != 1)
        {
            return -1;
        }
        if (pLocal1->n10 != pLocal1->p00->n08)
        {
            return -1;
        }
        nLocal2 = (unsigned char)sub_0000000140B644E0((Object_143806F20*)pArg1);
        if (pLocal1->n10 > 0 || !sub_00000001438066C0((Object_1438066C0*)pLocal1) || pLocal1->n78 < pLocal1->n74)
        {
            return 2;
        }
        pLocal1->n08 = 2;
        return 1;
    }
    case 4:
    {
        if (nArg2 != 2)
        {
            return -1;
        }
        if (pLocal1->n10 != pLocal1->p00->n08)
        {
            return -1;
        }
        nLocal2 = (unsigned char)sub_0000000140B644E0((Object_143806F20*)pArg1);
        if (!nLocal2)
        {
            return -1;
        }
        if (pLocal1->n10 > 0 || !sub_00000001438066C0((Object_1438066C0*)pLocal1) || pLocal1->n78 < pLocal1->n74)
        {
            return 3;
        }
        pLocal1->n08 = 1;
        return 4;
    }
    default:
        return 0;
    }
}

}
namespace dbg_143805BB0 {
typedef void (*Fn_143805BB0)(void*, void*);
struct Object_143805BB0;
struct Object_143805BB0_1;
struct Object_143805BB0_1
{
    Object_143805BB0* p00;                  // 0x00
    char _unk0x08[0x10];
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
};
struct Object_143805BB0
{
    char _unk0x00[0x30];
    Object_143805BB0_1* p30;                // 0x30
    char _unk0x38[0x8];
    Fn_143805BB0 p40;                       // 0x40
    void* p48;                              // 0x48
};

static __forceinline int sub_0000000143805BB0(Object_143805BB0* pArg1)
{
    if (!pArg1)
        return -2;
    Object_143805BB0_1* pLocal1 = pArg1->p30;
    if (!pLocal1)
        return -2;
    if (pLocal1->p00 != pArg1)
        return -2;
    if (pLocal1->p18)
        pArg1->p40(pArg1->p48, pLocal1->p18);
    if (pLocal1->p20)
        pArg1->p40(pArg1->p48, pLocal1->p20);
    if (pLocal1->p28)
        pArg1->p40(pArg1->p48, pLocal1->p28);
    pArg1->p40(pArg1->p48, pArg1->p30);
    pArg1->p30 = nullptr;
    return 0;
}

}
typedef struct Object_143805BB0 Object_143805BB0;
struct Object_143805BB0
{
    void* p00;                              // 0x00
    int n08;                                // 0x08
    int _unk0x0C;
    void* _unk0x10[1];
    void* p18;                              // 0x18
    int n20;                                // 0x20
    int _unk0x24;
    void* _unk0x28[2];
    void* (*p38)(void*, int, int);          // 0x38
    void (*p40)(void*, void*);              // 0x40
    void* p48;                              // 0x48
};

int sub_0000000140B63FE0(void*, int, int, int);   // 0x0000000140B63FE0
static __forceinline int sub_0000000143805950(void* a0, int a1) { return dbg_143805950::sub_0000000143805950((dbg_143805950::Object_143805950*)a0, a1); }
static __forceinline int sub_0000000143805BB0(Object_143805BB0* a0) { return dbg_143805BB0::sub_0000000143805BB0((dbg_143805BB0::Object_143805BB0*)a0); }

// 0x0000000140B653E0
int sub_0000000140B653E0(void* pArg1, int* pArg2, void* pArg3, int nArg4, int nArg5, int nArg6, int nArg7)
{
    Object_143805BB0 tLocal1;
    int nLocal2;
    if (!pArg1 || !pArg2 || !pArg3)
        return -2;
    tLocal1.p38 = 0;
    tLocal1.p40 = 0;
    tLocal1.p48 = 0;
    nLocal2 = sub_0000000140B63FE0(&tLocal1, 9, 0, 30);
    if (nLocal2 != 0)
        return nLocal2;
    tLocal1.p00 = pArg3;
    tLocal1.p18 = pArg1;
    tLocal1.n08 = nArg4;
    tLocal1.n20 = *pArg2;
    nLocal2 = sub_0000000143805950(&tLocal1, 2);
    if (nLocal2 == 3)
    {
    }
    else
    {
        if (nLocal2 != 4)
            goto Label20;
        *pArg2 -= tLocal1.n20;
        sub_0000000143805BB0(&tLocal1);
        return 0;
    }
    sub_0000000143805BB0(&tLocal1);
    return -8;
Label20:
    sub_0000000143805BB0(&tLocal1);
    return nLocal2;
}
