struct Obj140613F00
{
    void* p0;
    void (*pfn8)(void* pArg, int nValue);
};

// 0x0000000140613F00
void sub_0000000140613F00(Obj140613F00* pThis, void* pArg, const int* pValue)
{
    pThis->pfn8(pArg, *pValue);
}
