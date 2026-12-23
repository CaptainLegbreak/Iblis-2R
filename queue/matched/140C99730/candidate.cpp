struct Setting_00000001400A4060; struct Setting_00000001400A9380; struct Setting_00000001400AA4A0;
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs the getter result is stored both as an int and tested as nonzero here, so it returns a value; the definition is written as void
Setting_00000001400AA4A0* sub_00000001400AA4A0();   // 0x00000001400AA4A0
Setting_00000001400A9380* sub_00000001400A9380();   // 0x00000001400A9380
Setting_00000001400A4060* sub_00000001400AA810();   // 0x00000001400AA810
Setting_00000001400A4060* sub_00000001401D63F0();   // 0x00000001401D63F0

struct Options_140C99730
{
    char pad00[0x10];
    unsigned int nFlags;
    char pad14[4];
    bool b18;
    bool b19;
    char pad1A[2];
    int n1C;
    int n20;
};

// 0x0000000140C99730
void sub_0000000140C99730(Options_140C99730* pThis)
{
    pThis->b18 = sub_0000000140823E40(sub_00000001400AA4A0()) != 0;
    pThis->nFlags |= 1;
    pThis->b19 = sub_0000000140823E40(sub_00000001400A9380()) != 0;
    pThis->nFlags |= 2;
    pThis->n1C = sub_0000000140823E40(((void*)sub_00000001400AA810()));
    pThis->nFlags |= 4;
    pThis->n20 = sub_0000000140823E40(sub_00000001401D63F0());
    pThis->nFlags |= 8;
}
