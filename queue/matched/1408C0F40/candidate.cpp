struct D2Object1408C0F40Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08
};

void sub_0000000140884460(void** ppValue);   // 0x0000000140884460

// 0x00000001408C0F40
void sub_00000001408C0F40(D2Object1408C0F40Strc* pObject)
{
    void* pValue = pObject->pValue;
    sub_0000000140884460(&pValue);
}
