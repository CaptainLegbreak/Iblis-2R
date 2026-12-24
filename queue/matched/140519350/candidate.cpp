struct Registry_140173C70;

struct Owner_140519350
{
    Registry_140173C70* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_140519350
{
    Owner_140519350* pOwner;
    void** ppValue;
};

struct Pool_140173C70;
struct Registry_140173C70
{
    Pool_140173C70& sub_00000001405212C0();   // 0x00000001405212C0
};
void sub_000000014054F460(void** ppIterator, Capture_140519350 tCapture);   // 0x000000014054F460

// 0x0000000140519350
void sub_0000000140519350(Owner_140519350* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = (&(pOwner->pTable)->sub_00000001405212C0());
    Capture_140519350 tCapture = { pOwner, &pValue };
    sub_000000014054F460(&pIterator, tCapture);
}
