struct D2Object1408C1060Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08
};

void sub_0000000140883F00(void** ppValue);   // 0x0000000140883F00

// 0x00000001408C1060
void sub_00000001408C1060(D2Object1408C1060Strc* pObject)
{
    void* pValue = pObject->pValue;
    sub_0000000140883F00(&pValue);
}
