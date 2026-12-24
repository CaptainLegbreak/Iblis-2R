struct sub_0000000140A6E910_Range
{
    void* pBegin;
    void* pEnd;
};

// 0x0000000140A6E910
void sub_0000000140A6E910(char* pThis)
{
    sub_0000000140A6E910_Range* pRange = *(sub_0000000140A6E910_Range**)(pThis + 8);
    pRange->pEnd = pRange->pBegin;
}
