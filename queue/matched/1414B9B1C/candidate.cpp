// 0x00000001414B9B1C
void* sub_00000001414B9B1C(void* pFirst, void* (*pfnTarget)(void*, void*, int), void* pSecond, int nThird)
{
    return pfnTarget(pFirst, pSecond, nThird);
}
