struct D2Object14084FA40Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08
};

void sub_00000001408130C0(void** ppValue);   // 0x00000001408130C0

// 0x000000014084FA40
void sub_000000014084FA40(D2Object14084FA40Strc* pObject)
{
    void* pValue = pObject->pValue;
    sub_00000001408130C0(&pValue);
}
