struct Registry_1405214D0;

struct Owner_1405193A0
{
    Registry_1405214D0* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_1405193A0
{
    Owner_1405193A0* pOwner;
    void** ppValue;
};

struct Pool_1405214D0;
struct Registry_1405214D0
{
    Pool_1405214D0& Assure();   // 0x00000001405214D0
};
void sub_000000014054F720(void** ppIterator, Capture_1405193A0 tCapture);   // 0x000000014054F720

// 0x00000001405193A0
void sub_00000001405193A0(Owner_1405193A0* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = (&(pOwner->pTable)->Assure());
    Capture_1405193A0 tCapture = { pOwner, &pValue };
    sub_000000014054F720(&pIterator, tCapture);
}
