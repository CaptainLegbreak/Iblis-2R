struct Str140ACF160
{
    void* p0;
    short n8;
    short nA;
    int nC;
};

// 0x0000000140ACF160
int sub_0000000140ACF160(void* pThis, const Str140ACF160* pStr)
{
    if (pStr->n8 >= 0)
        return pStr->n8 >> 5;
    return pStr->nC;
}
