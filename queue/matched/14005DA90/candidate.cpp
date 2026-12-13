// The compiler's vector destructor iterator: destroys nCount elements of nSize bytes from last to first.
// 0x000000014005DA90
void sub_000000014005DA90(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnDtor)(void*))
{
    pArray = (char*)pArray + nSize * nCount;
    while (nCount-- > 0)
    {
        pArray = (char*)pArray - nSize;
        pfnDtor(pArray);
    }
}
