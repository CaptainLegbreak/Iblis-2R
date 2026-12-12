struct Obj140929640
{
    void* p0;
    void (* volatile pfn8)(void* p1, void* p2, float f3);
    void* p10;
    void* volatile p18;
};

// 0x0000000140929640
void sub_0000000140929640(Obj140929640* pThis, void* p2, const float* pValue)
{
    pThis->pfn8(pThis->p18, p2, *pValue);
}
