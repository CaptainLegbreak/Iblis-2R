// A callable's call: reads the int argument and passes it to the singleton's handler.
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void sub_0000000140800FF0(Instance_14152C930* pInstance, int nValue);   // 0x0000000140800FF0

// 0x0000000140097160
void sub_0000000140097160(void* pThis, const int* pValue)
{
    int nValue = *pValue;
    Instance_14152C930* pInstance = sub_00000001407EA880();
    sub_0000000140800FF0(pInstance, nValue);
}
