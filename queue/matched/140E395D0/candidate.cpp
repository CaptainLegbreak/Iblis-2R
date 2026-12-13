struct sub_0000000140E395D0_Vector
{
    float x;
    float y;
    float z;
};

struct sub_0000000140E395D0_Object
{
    char _000[0xF8];
    int bHasValue;
    sub_0000000140E395D0_Vector tValue;
};

// 0x0000000140E395D0
int sub_0000000140E395D0(sub_0000000140E395D0_Object* pObject, sub_0000000140E395D0_Vector** ppValue)
{
    sub_0000000140E395D0_Vector* pValue = *ppValue;
    if (pValue)
    {
        pObject->bHasValue = 1;
        pObject->tValue = *pValue;
        return 0;
    }

    return 8;
}
