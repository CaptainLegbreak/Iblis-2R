void* sub_0000000141209EA0();   // 0x0000000141209EA0
void sub_0000000141207C00(void* pObject, bool bValue);   // 0x0000000141207C00

// 0x00000001400DC890
void sub_00000001400DC890(void* pContext, const int* pValue)
{
    const int nValue = *pValue;
    void* pObject = sub_0000000141209EA0();
    sub_0000000141207C00(pObject, nValue != 0);
}
