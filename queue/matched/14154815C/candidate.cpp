// 0x000000014154815C
void* sub_000000014154815C(void* pFirst, void* (*pfnTarget)(void*, void*, int), void* pSecond, int nThird)
{
    return pfnTarget(pFirst, pSecond, nThird);
}
