int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs the getter result is stored both as an int and tested as nonzero here, so it returns a value; the definition is written as void
void* sub_00000001400991F0();   // 0x00000001400991F0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void* sub_0000000140098E80();   // 0x0000000140098E80
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void* sub_0000000140098FB0();   // 0x0000000140098FB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140098620();   // 0x0000000140098620

struct Options_140C1E020
{
    char pad00[0x10];
    unsigned int nFlags;
    char pad14[4];
    int n18;
    bool b1C;
    bool b1D;
    char pad1E[2];
    int n20;
};

// 0x0000000140C1E020
void sub_0000000140C1E020(Options_140C1E020* pThis)
{
    pThis->b1C = sub_00000001407B2D20(sub_00000001400991F0()) != 0;
    pThis->nFlags |= 1;
    pThis->n18 = sub_00000001407B2D20(sub_0000000140098E80());
    pThis->nFlags |= 2;
    pThis->b1D = sub_00000001407B2D20(sub_0000000140098FB0()) != 0;
    pThis->nFlags |= 4;
    pThis->n20 = sub_00000001407B2D20(((void*)sub_0000000140098620()));
    pThis->nFlags |= 8;
}
