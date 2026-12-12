struct sub_0000000140F6BFB0_Value
{
    void* p00;
    void* p08;
};

struct sub_0000000140F6BFB0_Object
{
    int n00;
    char _04[0x64];
    sub_0000000140F6BFB0_Value tValue;
};

void sub_0000000140F5D2B0(sub_0000000140F6BFB0_Object* pObject);   // 0x0000000140F5D2B0

// 0x0000000140F6BFB0
sub_0000000140F6BFB0_Object* sub_0000000140F6BFB0(sub_0000000140F6BFB0_Object* pObject, const sub_0000000140F6BFB0_Value* pValue)
{
    sub_0000000140F5D2B0(pObject);
    const sub_0000000140F6BFB0_Value tValue = *pValue;
    pObject->n00 = 1;
    pObject->tValue = tValue;
    return pObject;
}
