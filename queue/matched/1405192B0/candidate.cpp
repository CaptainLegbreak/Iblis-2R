// Runs a lookup on the object's key and hands the result to a callback that captures the object and its saved value.
struct sub_00000001405192B0_Object
{
    void* pKey;      // +0x00
    void* unk0x08;   // +0x08
    void* pValue;    // +0x10
};

struct sub_00000001405192B0_Closure
{
    sub_00000001405192B0_Object* pThis;
    void** ppValue;
};

struct Pool_1404DC640;
struct Registry_1404DC640
{
    Pool_1404DC640& Assure();   // 0x00000001404DC640
};
void sub_000000014054EFD0(void** ppResult, sub_00000001405192B0_Closure tClosure);   // 0x000000014054EFD0

// 0x00000001405192B0
void sub_00000001405192B0(sub_00000001405192B0_Object* pThis)
{
    void* pValue = pThis->pValue;
    void* pResult = (&((Registry_1404DC640*)(pThis->pKey))->Assure());
    sub_000000014054EFD0(&pResult, { pThis, &pValue });
}
