struct sub_0000000140BBE180_Object
{
    char unk0x00[0x3C];
    int nCount;                     // +0x3C
};

// 0x0000000140BBE180
int sub_0000000140BBE180(sub_0000000140BBE180_Object* pObject)
{
    return ++pObject->nCount;
}
