// 0x0000000140AD43C0
int sub_0000000140AD43C0(void* pUnused, unsigned short* pDest, int nCapacity, int* pStatus)
{
    if (*pStatus > 0)
        return 0;
    if (nCapacity < 1)
    {
        *pStatus = 15;
        return 1;
    }
    *(int*)pDest = 0;
    return 1;
}
