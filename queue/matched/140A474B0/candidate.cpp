struct Str140A474B0
{
    void* p0;
    short n8;
    short nA;
    int nC;
};

// 0x0000000140A474B0
int sub_0000000140A474B0(const Str140A474B0* pStr)
{
    if (pStr->n8 >= 0)
        return pStr->n8 >> 5;
    return pStr->nC;
}
