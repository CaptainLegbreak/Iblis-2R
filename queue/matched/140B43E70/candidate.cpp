struct sub_0000000140B43E70_Object
{
    char unk0x00[0x3C];
    int nCount;                     // +0x3C
};

// 0x0000000140B43E70
int sub_0000000140B43E70(sub_0000000140B43E70_Object* pObject)
{
    return ++pObject->nCount;
}
