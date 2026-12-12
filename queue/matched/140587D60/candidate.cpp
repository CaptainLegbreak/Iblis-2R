struct Table_140587D60;

struct Owner_140587D60
{
    Table_140587D60* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_140587D60
{
    Owner_140587D60* pOwner;
    void** ppValue;
};

void* sub_000000014058FC90(Table_140587D60* pTable);   // 0x000000014058FC90
void sub_00000001405BDF30(void** ppIterator, Capture_140587D60 tCapture);   // 0x00000001405BDF30

// 0x0000000140587D60
void sub_0000000140587D60(Owner_140587D60* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = sub_000000014058FC90(pOwner->pTable);
    Capture_140587D60 tCapture = { pOwner, &pValue };
    sub_00000001405BDF30(&pIterator, tCapture);
}
