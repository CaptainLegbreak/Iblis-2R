// The Debug build's source for this function (Iblis-2R-Debug 0x1409EE310) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14041DF40 {
static __forceinline int sub_000000014041DF40(int nArg1)
{
    return nArg1 >= 0 ? nArg1 : -nArg1;
}

}
namespace dbg_1409EE290 {
struct Object_1409EE290;
struct Object_1409EE290
{
    int an00[1];                            // 0x00
    char _unk0x04[0x20];
};

extern Object_1409EE290 g_000000014163C320[];   // 0x000000014163C320

static __forceinline void sub_00000001409EE290(int nArg1, int nArg2, int* pArg3, int* pArg4)
{
    *pArg3 = (&g_000000014163C320[nArg2 + 4])->an00[nArg1 + 4];
    *pArg4 = (&g_000000014163C320[nArg1 + 4])->an00[nArg2 + 4];
}

}
struct Object_1409EE310;
struct Room_140263330;
struct Object_1409EE310
{
    unsigned short n00;                     // 0x00
    unsigned short n02;                     // 0x02
    unsigned short n04;                     // 0x04
    unsigned short n06;                     // 0x06
    Room_140263330* p08;                    // 0x08
    char _unk0x10[0x20];
    int n30;                                // 0x30
    int n34;                                // 0x34
};

static __forceinline int sub_000000014041DF40(int a0) { return dbg_14041DF40::sub_000000014041DF40(a0); }
static __forceinline void sub_00000001409EE290(int a0, int a1, void* a2, void* a3) { dbg_1409EE290::sub_00000001409EE290(a0, a1, (int*)a2, (int*)a3); }
int sub_0000000140264150(Room_140263330*, int, int, int, int);   // 0x0000000140264150

// 0x0000000140223650
void sub_0000000140223650(Object_1409EE310* pArg1)
{
    int nLocal1 = pArg1->n04 - pArg1->n00;
    int nLocal2 = pArg1->n06 - pArg1->n02;
    int nLocal3 = sub_000000014041DF40(nLocal1);
    int nLocal4 = sub_000000014041DF40(nLocal2);
    if (nLocal3 < 5 && nLocal4 < 5)
    {
        if (nLocal3 == 0 && nLocal4 == 0)
            return;
        int nLocal5 = pArg1->n30;
        int nLocal6 = pArg1->n34;
        int nLocal7;
        int nLocal8;
        sub_00000001409EE290(nLocal1, nLocal2, &nLocal8, &nLocal7);
        int nLocal9 = pArg1->n04;
        int nLocal10 = pArg1->n06;
        int nLocal11 = nLocal3 > nLocal4 ? nLocal3 : nLocal4;
        while (nLocal11 < 5)
        {
            nLocal9 += nLocal8;
            nLocal10 += nLocal7;
            if (sub_0000000140264150(pArg1->p08, nLocal9, nLocal10, nLocal5, nLocal6))
                break;
            pArg1->n04 = (unsigned short)nLocal9;
            pArg1->n06 = (unsigned short)nLocal10;
            ++nLocal11;
        }
    }
}
