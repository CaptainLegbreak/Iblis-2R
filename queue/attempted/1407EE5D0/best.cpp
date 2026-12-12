// 0x00000001407EE5D0
int* sub_00000001407EE5D0(const float* pLeft, int* pOut, const float* pRight)
{
    for (int i = 0; i < 3; ++i)
        pOut[i] = pLeft[i] > pRight[i] ? 0 : -1;
    return pOut;
}
