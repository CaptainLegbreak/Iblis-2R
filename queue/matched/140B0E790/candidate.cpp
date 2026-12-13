struct CharIterator_0000000140B0E790
{
    void* pVtable;
    int nLength;
    int nIndex;
    int nBegin;
    int nEnd;
    const unsigned short* pText;
};

// 0x0000000140B0E790
unsigned short sub_0000000140B0E790(CharIterator_0000000140B0E790* pIterator, int nPosition)
{
    if (nPosition < pIterator->nBegin)
    {
        pIterator->nIndex = pIterator->nBegin;
    }
    else if (nPosition > pIterator->nEnd)
    {
        pIterator->nIndex = pIterator->nEnd;
    }
    else
    {
        pIterator->nIndex = nPosition;
    }
    if (pIterator->nIndex < pIterator->nEnd)
    {
        return pIterator->pText[pIterator->nIndex];
    }
    return 0xFFFF;
}
