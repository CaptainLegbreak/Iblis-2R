void* sub_0000000140E289B0();   // 0x0000000140E289B0
void sub_0000000140ED7EA0(void* pObject, int bValue);   // 0x0000000140ED7EA0

// 0x00000001400DCA90
void sub_00000001400DCA90(void* pContext, const int* pValue)
{
    const int nValue = *pValue;
    void* pObject = sub_0000000140E289B0();
    sub_0000000140ED7EA0(pObject, nValue != 0);
}
