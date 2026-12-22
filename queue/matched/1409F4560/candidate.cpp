struct sub_00000001409F4560Strc
{
    char pad0[0x18];
    unsigned int nFirst;
    unsigned int nCount;
    unsigned short* pValues;
};

// 0x00000001409F4560
int sub_00000001409F4560(sub_00000001409F4560Strc* p, unsigned int* pIndex)
{ sub_00000001409F4560Strc* k_p = p;
    unsigned int& nFirst = *(unsigned int*)&p; nFirst = k_p->nFirst;
    int nValue = 0;
    unsigned int i = *pIndex + 1;
    if (i < nFirst)
        i = nFirst;
    unsigned int nEnd = k_p->nCount + nFirst;
    for (; i < nEnd; ++i)
    {
        nValue = k_p->pValues[i];
        if (nValue)
        {
            *pIndex = i;
            return nValue;
        }
    }
    *pIndex = 0;
    return nValue;
}
