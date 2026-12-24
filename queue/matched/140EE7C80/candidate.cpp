struct sub_0000000140EE7C80_Value
{
    void* p00;
    void* p08;
};

struct sub_0000000140EE7C80_Object
{
    int n00;
    char _04[0x64];
    sub_0000000140EE7C80_Value tValue;
};

void sub_0000000140ED8F80(sub_0000000140EE7C80_Object* pObject);   // 0x0000000140ED8F80

// 0x0000000140EE7C80
sub_0000000140EE7C80_Object* sub_0000000140EE7C80(sub_0000000140EE7C80_Object* pObject, const sub_0000000140EE7C80_Value* pValue)
{
    sub_0000000140ED8F80(pObject);
    const sub_0000000140EE7C80_Value tValue = *pValue;
    pObject->n00 = 1;
    pObject->tValue = tValue;
    return pObject;
}
