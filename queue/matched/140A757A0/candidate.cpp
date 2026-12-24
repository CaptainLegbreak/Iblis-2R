struct sub_0000000140A757A0_Object
{
    char unk0x00[0x10];
    int nValue;                     // +0x10
};

// 0x0000000140A757A0
int sub_0000000140A757A0(sub_0000000140A757A0_Object* pObject)
{
    return pObject->nValue / 2;
}
