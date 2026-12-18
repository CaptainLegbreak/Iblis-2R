// The first member of the 8-byte value the object's method 0x140997610 returns for its arguments.

struct sub_00000001409989A0_Value
{
    void* pValue;
};

struct sub_00000001409989A0_Object
{
    sub_00000001409989A0_Value sub_0000000140997610(void* pArg, float fValue);   // 0x0000000140997610
};

// 0x00000001409989A0
void* sub_00000001409989A0(sub_00000001409989A0_Object* pObject, void* pArg, float fValue)
{
    return pObject->sub_0000000140997610(pArg, fValue).pValue;
}
