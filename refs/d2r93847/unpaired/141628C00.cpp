struct sub_0000000141628C00_Object
{
    void* pResult;                                   // +0x00
    void* pValue;                                    // +0x08
};

void* sub_000000014163FF90(void* pArg2, void* pArg1, void* pValue);   // 0x000000014163FF90

// 0x0000000141628C00
void sub_0000000141628C00(sub_0000000141628C00_Object* pObject, void* pArg1, void* pArg2)
{
    pObject->pResult = sub_000000014163FF90(pArg2, pArg1, pObject->pValue);
}
