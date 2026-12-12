struct D2Object1408C0970Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08
};

void sub_0000000140884F70(void** ppValue);   // 0x0000000140884F70

// 0x00000001408C0970
void sub_00000001408C0970(D2Object1408C0970Strc* pObject)
{
    void* pValue = pObject->pValue;
    sub_0000000140884F70(&pValue);
}
