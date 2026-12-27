// The Debug build's source for this function (Iblis-2R-Debug 0x143235B30) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14322D6B0 {
struct Object_14322D6B0;
struct Object_14322D6B0_1;
struct Object_14322D6B0_1
{
    char _unk0x00[0x10];
    void* p10;                              // 0x10
};
struct Object_14322D6B0
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    unsigned char n02;                      // 0x02
    unsigned char n03;                      // 0x03
};

int sub_000000014096A830(unsigned char const*, unsigned char const*);   // 0x000000014096A830
static __forceinline int Call_sub_000000014096A830(void* a0, void* a1) { return (int)sub_000000014096A830((unsigned char const*)a0, (unsigned char const*)a1); }
long cff_parse_real(unsigned char*, unsigned char*, long, long*);   // 0x000000014096A8E0
static __forceinline int Call_cff_parse_real(void* a0, void* a1, int a2, void* a3) { return (int)cff_parse_real((unsigned char*)a0, (unsigned char*)a1, (long)a2, (long*)a3); }

static __forceinline int sub_000000014322D6B0(Object_14322D6B0_1* pArg1, Object_14322D6B0** pArg2)
{
    if ((*pArg2)->n00 == 30)
        return Call_cff_parse_real(*pArg2, pArg1->p10, 0, nullptr) >> 16;
    else if ((*pArg2)->n00 == 255)
        return (short)(unsigned short)((unsigned int)((pArg2[0]->n01 << 16 | pArg2[0]->n02 << 8 | pArg2[0]->n03) + 128) >> 8);
    else
        return Call_sub_000000014096A830(*pArg2, pArg1->p10);
}

}
struct Object_143235B30;
struct Object_143235B30_1;
struct Object_143235B30_2;
struct Object_143235B30_2
{
    char _unk0x00[0x8];
};
struct Object_143235B30_1
{
    char _unk0x00[0x20];
    Object_143235B30_2* p20;                // 0x20
    char _unk0x28[0x10];
    Object_143235B30* p38;                  // 0x38
};
struct Object_143235B30
{
    char _unk0x00[0xB8];
    unsigned int nB8;                       // 0xB8
};

static __forceinline int sub_000000014322D6B0(void* a0, void* a1) { return dbg_14322D6B0::sub_000000014322D6B0((dbg_14322D6B0::Object_14322D6B0_1*)a0, (dbg_14322D6B0::Object_14322D6B0**)a1); }

// 0x000000014096B9F0
int sub_000000014096B9F0(Object_143235B30_1* pArg1)
{
    Object_143235B30* pLocal1 = pArg1->p38;
    Object_143235B30_2* pLocal2 = pArg1->p20;
    int nLocal3 = 0;
    if (!pLocal1)
        nLocal3 = 3;
    else
    {
        Object_143235B30_2* pLocal4 = pLocal2;
        pLocal1->nB8 = sub_000000014322D6B0(pArg1, pLocal4);
        ++pLocal2;
        if (pLocal1->nB8 > 513)
            pLocal1->nB8 = 513;
        if (pLocal1->nB8 < 513)
            pLocal1->nB8 = 513;
        do
        {
        } while (0);
    }
    return nLocal3;
}
