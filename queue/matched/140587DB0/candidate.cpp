struct Table_140587DB0;

struct Owner_140587DB0
{
    Table_140587DB0* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_140587DB0
{
    Owner_140587DB0* pOwner;
    void** ppValue;
};

void* sub_000000014058FEA0(Table_140587DB0* pTable);   // 0x000000014058FEA0
void sub_00000001405BE1F0(void** ppIterator, Capture_140587DB0 tCapture);   // 0x00000001405BE1F0

// 0x0000000140587DB0
void sub_0000000140587DB0(Owner_140587DB0* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = sub_000000014058FEA0(pOwner->pTable);
    Capture_140587DB0 tCapture = { pOwner, &pValue };
    sub_00000001405BE1F0(&pIterator, tCapture);
}
