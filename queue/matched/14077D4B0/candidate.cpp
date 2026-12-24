// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_14077D4B0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x000000014077D4B0
int* sub_000000014077D4B0(const float* pLeft, int* pOut, const float* pRight)
{
    DroppedBuffer_14077D4B0(3);
    for (int i = 0; i < 3; ++i)
        pOut[i] = pLeft[i] > pRight[i] ? 0 : -1;
    return pOut;
}
