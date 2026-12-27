// The Debug build's source for this function (Iblis-2R-Debug 0x143671220) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_143672B20 {
struct Link_140B19870;
struct List_140B19870;
struct Object_143672B20;
struct Object_143672B20_1;
struct Object_143672B20_1
{
    char _unk0x00[0x18];
    Object_143672B20* p18;                  // 0x18
    char _unk0x20[0x18];
    unsigned char n38;                      // 0x38
};
struct Object_143672B20
{
    char _unk0x00[0x478];
    unsigned char n478;                     // 0x478
};

void sub_0000000140B19870(List_140B19870*, Link_140B19870*, void*);   // 0x0000000140B19870

static __forceinline void sub_0000000143672B20(Object_143672B20_1* pArg1)
{
    Object_143672B20* pLocal1 = pArg1->p18;
    if (pLocal1)
        sub_0000000140B19870((List_140B19870*)(&pLocal1->n478), (Link_140B19870*)(&pArg1->n38), nullptr);
    pArg1->p18 = nullptr;
}

}
namespace dbg_143697AF0 {
struct Object_143697AF0;
struct Object_143697AF0_1;
struct Object_143697AF0
{
    char _unk0x00[0x84];
    int n84;                            // 0x84
};
struct Object_143697AF0_1
{
    char _unk0x00[0x3A9];
    unsigned char n3A9;                 // 0x3A9
    char _unk0x3AA[0x3E];
    Object_143697AF0* p3E8;             // 0x3E8
};

static __forceinline void sub_0000000143697AF0(Object_143697AF0_1* pArg1, int nArg2)
{
    do
    {
    } while (false);
    unsigned char nLocal1 = (nArg2 == 1 || (nArg2 == 2 && !(pArg1->p3E8->n84 & 512))) == false ? 0 : 1;
    if (nArg2 == 2 && pArg1->p3E8->n84 & 512)
    {
        return;
    }
    if (nLocal1 != pArg1->n3A9)
    {
        pArg1->n3A9 = nLocal1;
    }
}

}
namespace dbg_1436A8AA0 {
struct Link_140B19870;
struct List_140B19870;
struct Object_1436A8AA0;
struct Object_1436A8AA0
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
    char _unk0x10[0x8];
    unsigned long long n18;             // 0x18
};

void sub_0000000140B19870(List_140B19870*, Link_140B19870*, void*);   // 0x0000000140B19870

static __forceinline void sub_00000001436A8AA0(Object_1436A8AA0* pArg1, void* pArg2)
{
    if (pArg1)
    {
        while (pArg1->n18 > 0)
        {
            sub_0000000140B19870((List_140B19870*)pArg1, (Link_140B19870*)pArg1->p08, pArg2);
        }
    }
}

}
struct Link_140B19870;
struct List_140B19870;
struct Object_143672730_1;
struct Object_1436842C0_3;
struct Object_1436843C0;
struct Object_1436843C0_1;
struct Object_1436A8AA0;
struct Object_143671220;
struct Object_143671220_1;
struct Object_143671220_2;
struct Object_143671220_3;
struct Object_143671220_4;
struct Object_143671220_5;
struct Object_143671220_6;
struct Object_143671220
{
    int n00;                            // 0x00
    char _unk0x04[0x4];
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    void* p20;                          // 0x20
    char _unk0x28[0x18];
    unsigned char n40;                  // 0x40
    char _unk0x41[0x149];
    unsigned char n18A;                 // 0x18A
};
struct Object_143671220_1
{
    int n00;                            // 0x00
    char _unk0x04[0x4];
    Object_143671220_6* p08;            // 0x08
    Object_143671220_5* p10;            // 0x10
    Object_143671220_2* p18;            // 0x18
    void* p20;                          // 0x20
    char _unk0x28[0x28];
    int n50;                            // 0x50
    int n54;                            // 0x54
    char _unk0x58[0x70];
    void* pC8;                          // 0xC8
    int nD0;                            // 0xD0
    char _unk0xD4[0x4];
    void* pD8;                          // 0xD8
    char _unk0xE0[0xBE0];
    void* pCC0;                         // 0xCC0
    char _unk0xCC8[0x18];
    int nCE0;                           // 0xCE0
    char _unk0xCE4[0x1CC];
    unsigned char nEB0;                 // 0xEB0
};
struct Object_143671220_2
{
    void* p00;                          // 0x00
};
struct Object_143671220_3
{
    void* p00;                          // 0x00
    char _unk0x08[0x8];
    void* p10;                          // 0x10
};
struct Object_143671220_4
{
    char _unk0x00[0x20];
    void* p20;                          // 0x20
};
struct Object_143671220_5
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
};
struct Object_143671220_6
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
};

void sub_0000000140B00860(void*);   // 0x0000000140B00860
static __forceinline void Call_sub_0000000140B00860(Object_143672730_1* a0) { sub_0000000140B00860((void*)a0); }
void sub_0000000140B00490(void*);   // 0x0000000140B00490
static __forceinline void sub_0000000143672B20(void* a0) { dbg_143672B20::sub_0000000143672B20((dbg_143672B20::Object_143672B20_1*)a0); }
void sub_0000000140AFF860(void*, void*);   // 0x0000000140AFF860
int sub_0000000140AFCD40(Object_1436842C0_3*, int, unsigned char);   // 0x0000000140AFCD40
struct Owner_0000000140AFD280;
struct Unit_0000000140AFD280;
int sub_0000000140AFD280(Owner_0000000140AFD280* pOwner, Unit_0000000140AFD280* pUnit);   // 0x0000000140AFD280
bool sub_0000000140B15770(Object_1436843C0_1*, Object_1436843C0*, void*, int(*)(void*,void*,void*));   // 0x0000000140B15770
// iblis: differs the debug build's source gives it this prototype
static __forceinline void sub_0000000143697AF0(void* a0, int a1) { dbg_143697AF0::sub_0000000143697AF0((dbg_143697AF0::Object_143697AF0_1*)a0, a1); }
void sub_0000000140B19870(List_140B19870*, Link_140B19870*, void*);   // 0x0000000140B19870
static __forceinline void sub_00000001436A8AA0(Object_1436A8AA0* a0, void* a1) { dbg_1436A8AA0::sub_00000001436A8AA0((dbg_1436A8AA0::Object_1436A8AA0*)a0, (void*)a1); }

// 0x0000000140AFD2C0
int sub_0000000140AFD2C0(Object_143671220* pArg1, Object_143671220_1* pArg2)
{
    void* pLocal1 = pArg2;
    if (!pArg1 || pArg1->n00 != 0xBAB1E)
    {
        return 1;
    }
    if (!pArg2 || pArg2->n00 != -0x3F212453)
    {
        return 2;
    }
    if (!pArg2->pD8)
    {
        return 0;
    }
    if (pArg2->pD8 != pArg1)
    {
        return 2;
    }
    if (pArg1->n18A)
    {
        return 8;
    }
    unsigned char nLocal2 = (pArg2->n50 < 15) == false ? 0 : 1;
    unsigned char nLocal3 = (pArg2->p18 && pArg2->p18->p00 == pLocal1) == false ? 0 : 1;
    if (nLocal2)
    {
        --pArg1->n1C;
    }
    if (pArg2->p18 && pArg2->n50 > 8 && pArg2->n50 < 15)
    {
        pArg2->p18->p00 = pLocal1;
        sub_0000000143697AF0(pArg2->p18, 2);
        nLocal3 = 1;
    }
    if (pArg2->p18 && nLocal3)
    {
        sub_0000000140AFCD40((Object_1436842C0_3*)pArg2, pArg2->n54, nLocal2);
    }
    Call_sub_0000000140B00860((Object_143672730_1*)pArg2);
    if (pArg2->p20)
    {
        sub_0000000140B19870((List_140B19870*)(&pArg1->n40), (Link_140B19870*)(&pArg2->p20), 0);
    }
    if (pArg2->nD0 == 1)
    {
        pArg2->pC8 = 0;
        pArg2->nD0 = 0;
    }
    sub_00000001436A8AA0((Object_1436A8AA0*)(&pArg2->nEB0), 0);
    pArg2->n50 = 15;
    sub_0000000140AFF860(pArg1, pLocal1);
    sub_0000000143672B20(pArg2);
    if (pArg2->nCE0 != -1)
    {
        sub_0000000140B15770((Object_1436843C0_1*)pArg2, (Object_1436843C0*)pArg2->pCC0, 0, (int(*)(void*,void*,void*))sub_0000000140AFD280);
    }
    pArg2->pCC0 = 0;
    pArg2->pD8 = 0;
    Object_143671220_3* pLocal4 = (Object_143671220_3*)pArg1->p20;
    for (; pLocal4; pLocal4 = (Object_143671220_3*)pLocal4->p10)
    {
        Object_143671220_4* pLocal5 = (Object_143671220_4*)pLocal4->p00;
        if (pLocal5->p20 == pLocal1)
        {
            sub_0000000140B19870((List_140B19870*)(&pArg1->p20), (Link_140B19870*)pLocal4, 0);
            break;
        }
    }
    if (pArg2->p10)
    {
        pArg2->p10->p08 = pArg2->p08;
    }
    else
    {
        pArg1->p08 = pArg2->p08;
    }
    if (pArg2->p08)
    {
        pArg2->p08->p10 = pArg2->p10;
    }
    else
    {
        pArg1->p10 = pArg2->p10;
    }
    --pArg1->n18;
    sub_0000000140B00490(pArg1);
    return 0;
}
