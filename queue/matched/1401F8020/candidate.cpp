// The Debug build's source for this function (Iblis-2R-Debug 0x1409A6230) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_1409A6230;
struct Object_1409A6230_1;
struct Object_1409A6230_1
{
    char _unk0x00[0xC];
    int n0C;                                // 0x0C
    void* p10;                              // 0x10
    char _unk0x18[0x1A0];
    Object_1409A6230_1* p1B8;               // 0x1B8
    char _unk0x1C0[0x3C];
    int n1FC;                               // 0x1FC
};
struct Object_1409A6230_2
{
    char _unk0x00[0x868];
    Object_1409A6230_1* p868;               // 0x868
};
struct Object_1409A6230
{
    char _unk0x00[0x70];
    Object_1409A6230_2* p70;                // 0x70
};

void sub_0000000140211440(unsigned char, void*, int);   // 0x0000000140211440
int sub_0000000140211970(unsigned char, void*);   // 0x0000000140211970

// 0x00000001401F8020
void sub_00000001401F8020(unsigned char nArg1, Object_1409A6230* pArg2)
{
    Object_1409A6230* pLocal1 = pArg2;
    Object_1409A6230_1* pLocal2 = nullptr;
    pLocal2 = pLocal1->p70->p868;
    for (; pLocal2; pLocal2 = pLocal2->p1B8)
    {
        if (pLocal2->n0C != 0 || !pLocal2->p10)
            continue;
        if (pLocal2->n1FC != 0)
        {
            --pLocal2->n1FC;
            continue;
        }
        if (sub_0000000140211970(nArg1, pLocal2))
            sub_0000000140211440(nArg1, pLocal2, 1);
        else
            pLocal2->n1FC = 10;
    }
}
