struct D2Object14084F5C0Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08
};

void sub_0000000140813670(void** ppValue);   // 0x0000000140813670

// 0x000000014084F5C0
void sub_000000014084F5C0(D2Object14084F5C0Strc* pObject)
{
    void* pValue = pObject->pValue;
    sub_0000000140813670(&pValue);
}
