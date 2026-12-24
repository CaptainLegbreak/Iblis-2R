struct sub_00000001400BDC40_Object
{
    char unk0x00[0x30];
    bool bFlag30;                   // +0x30
    char unk0x31[0x7];
    bool bFlag38;                   // +0x38
};

// 0x00000001400BDC40
void sub_00000001400BDC40(sub_00000001400BDC40_Object* pObject)
{
    pObject->bFlag38 = false;
    pObject->bFlag30 = false;
}
