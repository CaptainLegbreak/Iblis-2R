// A callable's call: reads the int argument and passes it to the singleton's handler.
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
void sub_000000014080A340(Instance_14152C930* pInstance, int nValue);   // 0x000000014080A340

// 0x0000000140096FB0
void sub_0000000140096FB0(void* pThis, const int* pValue)
{
    int nValue = *pValue;
    Instance_14152C930* pInstance = sub_00000001407EA880();
    sub_000000014080A340(pInstance, nValue);
}
