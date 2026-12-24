struct Str140A553D0
{
    void* p0;
    short n8;
    short nA;
    int nC;
};

// 0x0000000140A553D0
int sub_0000000140A553D0(void* pThis, const Str140A553D0* pStr)
{
    if (pStr->n8 >= 0)
        return pStr->n8 >> 5;
    return pStr->nC;
}
