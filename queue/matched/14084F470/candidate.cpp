struct D2Object14084F470Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08
};

void sub_0000000140813BD0(void** ppValue);   // 0x0000000140813BD0

// 0x000000014084F470
void sub_000000014084F470(D2Object14084F470Strc* pObject)
{
    void* pValue = pObject->pValue;
    sub_0000000140813BD0(&pValue);
}
