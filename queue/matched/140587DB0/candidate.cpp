struct Registry_14058FEA0;

struct Owner_140587DB0
{
    Registry_14058FEA0* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_140587DB0
{
    Owner_140587DB0* pOwner;
    void** ppValue;
};

struct Pool_14058FEA0;
struct Registry_14058FEA0
{
    Pool_14058FEA0& Assure();   // 0x000000014058FEA0
};
void sub_00000001405BE1F0(void** ppIterator, Capture_140587DB0 tCapture);   // 0x00000001405BE1F0

// 0x0000000140587DB0
void sub_0000000140587DB0(Owner_140587DB0* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = (&(pOwner->pTable)->Assure());
    Capture_140587DB0 tCapture = { pOwner, &pValue };
    sub_00000001405BE1F0(&pIterator, tCapture);
}
