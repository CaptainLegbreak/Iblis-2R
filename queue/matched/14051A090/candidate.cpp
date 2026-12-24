struct Registry_14051F1C0;

struct Owner_14051A090
{
    Registry_14051F1C0* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_14051A090
{
    Owner_14051A090* pOwner;
    void** ppValue;
};

struct Pool_14051F1C0;
struct Registry_14051F1C0
{
    Pool_14051F1C0& Assure();   // 0x000000014051F1C0
};
void sub_000000014054F970(void** ppIterator, Capture_14051A090 tCapture);   // 0x000000014054F970

// 0x000000014051A090
void sub_000000014051A090(Owner_14051A090* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = (&(pOwner->pTable)->Assure());
    Capture_14051A090 tCapture = { pOwner, &pValue };
    sub_000000014054F970(&pIterator, tCapture);
}
