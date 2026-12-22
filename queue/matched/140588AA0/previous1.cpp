struct Table_140588AA0;

struct Owner_140588AA0
{
    Table_140588AA0* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_140588AA0
{
    Owner_140588AA0* pOwner;
    void** ppValue;
};

void* sub_000000014058DB90(Table_140588AA0* pTable);   // 0x000000014058DB90
void sub_00000001405BE440(void** ppIterator, Capture_140588AA0 tCapture);   // 0x00000001405BE440

// 0x0000000140588AA0
void sub_0000000140588AA0(Owner_140588AA0* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = sub_000000014058DB90(pOwner->pTable);
    Capture_140588AA0 tCapture = { pOwner, &pValue };
    sub_00000001405BE440(&pIterator, tCapture);
}
