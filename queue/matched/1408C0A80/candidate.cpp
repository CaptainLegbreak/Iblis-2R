struct D2Object1408C0A80Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08
};

void sub_0000000140884D50(void** ppValue);   // 0x0000000140884D50

// 0x00000001408C0A80
void sub_00000001408C0A80(D2Object1408C0A80Strc* pObject)
{
    void* pValue = pObject->pValue;
    sub_0000000140884D50(&pValue);
}
