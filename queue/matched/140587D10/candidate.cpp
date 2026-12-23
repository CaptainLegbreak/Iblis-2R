struct Registry_140593820;

struct Owner_140587D10
{
    Registry_140593820* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_140587D10
{
    Owner_140587D10* pOwner;
    void** ppValue;
};

struct Pool_140593820;
struct Registry_140593820
{
    Pool_140593820& Assure();   // 0x0000000140593820
};
void sub_00000001405BDCE0(void** ppIterator, Capture_140587D10 tCapture);   // 0x00000001405BDCE0

// 0x0000000140587D10
void sub_0000000140587D10(Owner_140587D10* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = (&(pOwner->pTable)->Assure());
    Capture_140587D10 tCapture = { pOwner, &pValue };
    sub_00000001405BDCE0(&pIterator, tCapture);
}
