struct sub_0000000140AEF530_Object
{
    char unk0x00[0x10];
    int nValue;                     // +0x10
};

// 0x0000000140AEF530
int sub_0000000140AEF530(sub_0000000140AEF530_Object* pObject)
{
    return pObject->nValue / 2;
}
