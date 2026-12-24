int sub_00000001413A58E0(int nValue, int nIndex);   // 0x00000001413A58E0
bool sub_00000001413A5450(int nValue);   // 0x00000001413A5450

// 0x0000000140A68130
bool sub_0000000140A68130(void* pThis, int nValue)
{
    if ((sub_00000001413A58E0(nValue, 1) >> 8) & 1)
        return true;
    return sub_00000001413A5450(nValue);
}
