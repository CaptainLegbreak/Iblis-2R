struct Str140AC1240
{
    void* p0;
    short n8;
    short nA;
    int nC;
};

// 0x0000000140AC1240
int sub_0000000140AC1240(const Str140AC1240* pStr)
{
    if (pStr->n8 >= 0)
        return pStr->n8 >> 5;
    return pStr->nC;
}
