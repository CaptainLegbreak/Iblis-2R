struct Registry_14058D980;

struct Owner_1405898A0
{
    Registry_14058D980* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_1405898A0
{
    Owner_1405898A0* pOwner;
    void** ppValue;
};

struct Pool_14058D980;
struct Registry_14058D980
{
    Pool_14058D980& Assure();   // 0x000000014058D980
};
void sub_00000001405BE680(void** ppIterator, Capture_1405898A0 tCapture);   // 0x00000001405BE680

// 0x00000001405898A0
void sub_00000001405898A0(Owner_1405898A0* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = (&(pOwner->pTable)->Assure());
    Capture_1405898A0 tCapture = { pOwner, &pValue };
    sub_00000001405BE680(&pIterator, tCapture);
}
