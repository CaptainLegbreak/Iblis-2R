// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_1407EE5D0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x00000001407EE5D0
int* sub_00000001407EE5D0(const float* pLeft, int* pOut, const float* pRight)
{
    DroppedBuffer_1407EE5D0(3);
    for (int i = 0; i < 3; ++i)
        pOut[i] = pLeft[i] > pRight[i] ? 0 : -1;
    return pOut;
}
