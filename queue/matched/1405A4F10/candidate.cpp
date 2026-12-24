struct Obj1405A4F10
{
    void* p0;
    void (*pfn8)(void* pArg, int nValue);
};

// 0x00000001405A4F10
void sub_00000001405A4F10(Obj1405A4F10* pThis, void* pArg, const int* pValue)
{
    pThis->pfn8(pArg, *pValue);
}
