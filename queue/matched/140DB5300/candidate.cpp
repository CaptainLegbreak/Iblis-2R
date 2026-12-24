struct sub_0000000140DB5300_Vector
{
    float x;
    float y;
    float z;
};

struct sub_0000000140DB5300_Object
{
    char _000[0xF8];
    int bHasValue;
    sub_0000000140DB5300_Vector tValue;
};

// 0x0000000140DB5300
int sub_0000000140DB5300(sub_0000000140DB5300_Object* pObject, sub_0000000140DB5300_Vector** ppValue)
{
    sub_0000000140DB5300_Vector* pValue = *ppValue;
    if (pValue)
    {
        pObject->bHasValue = 1;
        pObject->tValue = *pValue;
        return 0;
    }

    return 8;
}
