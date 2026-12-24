void sub_0000000140752EC0(void* pMemory, unsigned long long nBytes);   // 0x0000000140752EC0
struct String140753A20
{
    union
    {
        char szBuffer[16];
        char* pData;
    };
    unsigned long long nSize;
    unsigned long long nCapacity;
};

// Move assignment: frees our heap text, takes the other string's storage and leaves it empty.
// 0x0000000140753A20
String140753A20* sub_0000000140753A20(String140753A20* pThis, String140753A20* pOther)
{
    if (pThis != pOther)
    {
        unsigned long long nCapacity = pThis->nCapacity;
        if (nCapacity >= 16)
        {
            sub_0000000140752EC0(pThis->pData, nCapacity + 1);
        }
        pThis->nCapacity = 15;
        pThis->nSize = 0;
        pThis->szBuffer[0] = 0;
        *pThis = *pOther;
        pOther->nSize = 0;
        pOther->nCapacity = 15;
        pOther->szBuffer[0] = 0;
    }
    return pThis;
}
