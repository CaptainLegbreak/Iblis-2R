struct sub_000000014006DF60_Object
{
    char _00[0xB9];
    bool bB9;
    char _BA[0x1A];
    unsigned short nD4;
    unsigned short nD6;
};

void sub_00000001400B2F80(sub_000000014006DF60_Object* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80

// 0x000000014006DF60
void sub_000000014006DF60(sub_000000014006DF60_Object* pObject)
{
    if (pObject->bB9)
    {
        sub_00000001400B2F80(pObject, pObject->nD4, pObject->nD6, 2, 0, 0);
    }
}
