unsigned char* sub_0000000140E21140();   // 0x0000000140E21140

// 0x00000001400DCC40
void sub_00000001400DCC40(void* pUnused, int* pValue)
{
    float fValue = (float)*pValue;
    *(float*)(sub_0000000140E21140() + 0x8E4C) = fValue;
}
