struct Setting_0000000140093760; struct Setting_00000001400987B0; struct Setting_00000001400998D0;
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
// iblis: differs the getter result is stored both as an int and tested as nonzero here, so it returns a value; the definition is written as void
Setting_00000001400998D0* sub_00000001400998D0();   // 0x00000001400998D0
Setting_00000001400987B0* sub_00000001400987B0();   // 0x00000001400987B0
Setting_0000000140093760* sub_0000000140099C40();   // 0x0000000140099C40
Setting_0000000140093760* sub_0000000140193F90();   // 0x0000000140193F90

struct Options_140C1DC30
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

// 0x0000000140C1DC30
void sub_0000000140C1DC30(Options_140C1DC30* pThis)
{
    pThis->b18 = sub_00000001407B2D20(sub_00000001400998D0()) != 0;
    pThis->nFlags |= 1;
    pThis->b19 = sub_00000001407B2D20(sub_00000001400987B0()) != 0;
    pThis->nFlags |= 2;
    pThis->n1C = sub_00000001407B2D20(((void*)sub_0000000140099C40()));
    pThis->nFlags |= 4;
    pThis->n20 = sub_00000001407B2D20(sub_0000000140193F90());
    pThis->nFlags |= 8;
}
