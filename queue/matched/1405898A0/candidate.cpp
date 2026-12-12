struct Table_1405898A0;

struct Owner_1405898A0
{
    Table_1405898A0* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_1405898A0
{
    Owner_1405898A0* pOwner;
    void** ppValue;
};

void* sub_000000014058D980(Table_1405898A0* pTable);   // 0x000000014058D980
void sub_00000001405BE680(void** ppIterator, Capture_1405898A0 tCapture);   // 0x00000001405BE680

// 0x00000001405898A0
void sub_00000001405898A0(Owner_1405898A0* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = sub_000000014058D980(pOwner->pTable);
    Capture_1405898A0 tCapture = { pOwner, &pValue };
    sub_00000001405BE680(&pIterator, tCapture);
}
