int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs the getter result is stored both as an int and tested as nonzero here, so it returns a value; the definition is written as void
void* sub_00000001400A9DC0();   // 0x00000001400A9DC0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void* sub_00000001400A9A50();   // 0x00000001400A9A50
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void* sub_00000001400A9B80();   // 0x00000001400A9B80
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_00000001400A91F0();   // 0x00000001400A91F0

struct Options_140C99B20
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

// 0x0000000140C99B20
void sub_0000000140C99B20(Options_140C99B20* pThis)
{
    pThis->b1C = sub_0000000140823E40(sub_00000001400A9DC0()) != 0;
    pThis->nFlags |= 1;
    pThis->n18 = sub_0000000140823E40(sub_00000001400A9A50());
    pThis->nFlags |= 2;
    pThis->b1D = sub_0000000140823E40(sub_00000001400A9B80()) != 0;
    pThis->nFlags |= 4;
    pThis->n20 = sub_0000000140823E40(((void*)sub_00000001400A91F0()));
    pThis->nFlags |= 8;
}
