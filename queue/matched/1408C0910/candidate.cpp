int* sub_000000014077D4B0(const float* pLeft, int* pOut, const float* pRight);   // 0x000000014077D4B0

// 0x00000001408C0910
bool sub_00000001408C0910(char* pThis)
{
    int aValues[3];
    int* pValue = sub_000000014077D4B0((const float*)pThis, aValues, (const float*)(pThis + 0xC));
    for (unsigned int i = 0; i < 3; i++, pValue++)
    {
        if (*pValue == 0)
            return false;
    }
    return true;
}
