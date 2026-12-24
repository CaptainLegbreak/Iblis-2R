struct D2Object14084F580Strc
{
    void* p0;                           // 0x00
    void* pValue;                       // 0x08
};

void sub_00000001408139B0(void** ppValue);   // 0x00000001408139B0

// 0x000000014084F580
void sub_000000014084F580(D2Object14084F580Strc* pObject)
{
    void* pValue = pObject->pValue;
    sub_00000001408139B0(&pValue);
}
