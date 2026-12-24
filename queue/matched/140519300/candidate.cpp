struct Registry_140524E90;

struct Owner_140519300
{
    Registry_140524E90* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_140519300
{
    Owner_140519300* pOwner;
    void** ppValue;
};

struct Pool_140524E90;
struct Registry_140524E90
{
    Pool_140524E90& Assure();   // 0x0000000140524E90
};
void sub_000000014054F210(void** ppIterator, Capture_140519300 tCapture);   // 0x000000014054F210

// 0x0000000140519300
void sub_0000000140519300(Owner_140519300* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = (&(pOwner->pTable)->Assure());
    Capture_140519300 tCapture = { pOwner, &pValue };
    sub_000000014054F210(&pIterator, tCapture);
}
