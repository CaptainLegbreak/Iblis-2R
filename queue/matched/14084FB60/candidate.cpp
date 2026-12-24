struct D2Object14084FB60Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08
};

void sub_0000000140812B60(void** ppValue);   // 0x0000000140812B60

// 0x000000014084FB60
void sub_000000014084FB60(D2Object14084FB60Strc* pObject)
{
    void* pValue = pObject->pValue;
    sub_0000000140812B60(&pValue);
}
