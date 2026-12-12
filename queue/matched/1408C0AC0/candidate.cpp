struct D2Object1408C0AC0Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08
};

void sub_0000000140884A10(void** ppValue);   // 0x0000000140884A10

// 0x00000001408C0AC0
void sub_00000001408C0AC0(D2Object1408C0AC0Strc* pObject)
{
    void* pValue = pObject->pValue;
    sub_0000000140884A10(&pValue);
}
