struct sub_0000000140C7B880_Owner;

struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140093890();   // 0x0000000140093890
Setting_0000000140093760* sub_00000001400939C0();   // 0x00000001400939C0
Setting_0000000140093760* sub_0000000140093AF0();   // 0x0000000140093AF0
int sub_00000001407B2D20(void* pObject);   // 0x00000001407B2D20
void sub_0000000140C7C160(sub_0000000140C7B880_Owner* pThis);   // 0x0000000140C7C160

struct sub_0000000140C7D5D0_Object
{
    char aUnk000[0x1E0];
    int nFirst;    // 0x1E8
    int nSecond;   // 0x1EC
    int nThird;    // 0x1F0
};

// 0x0000000140C7D5D0
void sub_0000000140C7D5D0(sub_0000000140C7D5D0_Object* pObject)
{
    pObject->nFirst = sub_00000001407B2D20(((void*)sub_0000000140093890()));
    pObject->nSecond = sub_00000001407B2D20(((void*)sub_00000001400939C0()));
    pObject->nThird = sub_00000001407B2D20(((void*)sub_0000000140093AF0()));
    sub_0000000140C7C160(reinterpret_cast<sub_0000000140C7B880_Owner*>(pObject));
}
