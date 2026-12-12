struct sub_0000000140077B70_Object
{
    char _00[0xB9];
    bool bB9;
    char _BA[0x1A];
    unsigned short nD4;
    unsigned short nD6;
};

void sub_00000001400CA530(sub_0000000140077B70_Object* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530

// 0x0000000140077B70
void sub_0000000140077B70(sub_0000000140077B70_Object* pObject)
{
    if (pObject->bB9)
    {
        sub_00000001400CA530(pObject, pObject->nD4, pObject->nD6, 2, 0, 0);
    }
}
