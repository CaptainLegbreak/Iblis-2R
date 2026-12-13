struct Stack_140B0E860
{
    char pad[0xc];
    int nCount;
    int nMin;
    char pad2[4];
    unsigned short* pData;
};

// 0x0000000140B0E860
unsigned short sub_0000000140B0E860(Stack_140B0E860* p)
{
    int n = p->nCount;
    if (n > p->nMin)
    {
        p->nCount = n - 1;
        return p->pData[n - 1];
    }
    return 0xffff;
}
