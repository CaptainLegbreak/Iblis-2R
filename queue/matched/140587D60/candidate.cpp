struct Registry_1401B15C0;

struct Owner_140587D60
{
    Registry_1401B15C0* pTable;   // 0x00
    char pad8[0x10 - 8];
    void* pValue;        // 0x10
};

struct Capture_140587D60
{
    Owner_140587D60* pOwner;
    void** ppValue;
};

struct Pool_1401B15C0;
struct Registry_1401B15C0
{
    Pool_1401B15C0& sub_000000014058FC90();   // 0x000000014058FC90
};
void sub_00000001405BDF30(void** ppIterator, Capture_140587D60 tCapture);   // 0x00000001405BDF30

// 0x0000000140587D60
void sub_0000000140587D60(Owner_140587D60* pOwner)
{
    void* pValue = pOwner->pValue;
    void* pIterator = (&(pOwner->pTable)->sub_000000014058FC90());
    Capture_140587D60 tCapture = { pOwner, &pValue };
    sub_00000001405BDF30(&pIterator, tCapture);
}
