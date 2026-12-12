struct sub_00000001400D53D0_Object
{
    char unk0x00[0x30];
    bool bFlag30;                   // +0x30
    char unk0x31[0x7];
    bool bFlag38;                   // +0x38
};

// 0x00000001400D53D0
void sub_00000001400D53D0(sub_00000001400D53D0_Object* pObject)
{
    pObject->bFlag38 = false;
    pObject->bFlag30 = false;
}
