int* sub_00000001407EE5D0(const float* pLeft, int* pOut, const float* pRight);   // 0x00000001407EE5D0

// 0x0000000140932180
bool sub_0000000140932180(char* pThis)
{
    int aValues[3];
    int* pValue = sub_00000001407EE5D0((const float*)pThis, aValues, (const float*)(pThis + 0xC));
    for (unsigned int i = 0; i < 3; i++, pValue++)
    {
        if (*pValue == 0)
            return false;
    }
    return true;
}
