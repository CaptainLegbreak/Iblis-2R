// The Debug build's source for this function (Iblis-2R-Debug 0x140A73880) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_140A73880;
struct Object_140A73880
{
    char _unk0x00[0x10];
    unsigned char n10;                      // 0x10
    char _unk0x11[0x7];
    void** p18;                             // 0x18
};

// 0x000000014023DA60
int sub_000000014023DA60(Object_140A73880* pArg1, int nArg2, int nArg3, unsigned char nArg4, unsigned char nArg5)
{
    for (int nLocal1 = nArg3; nLocal1 < nArg3 + nArg5; ++nLocal1)
    {
        void** pLocal2 = &pArg1->p18[nLocal1 * pArg1->n10];
        for (int nLocal3 = nArg2; nLocal3 < nArg2 + nArg4; ++nLocal3)
        {
            if (pLocal2[nLocal3])
                return 0;
        }
    }
    return 1;
}
