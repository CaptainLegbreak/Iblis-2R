// Runs a lookup on the object's key and hands the result to a callback that captures the object and its saved value.
struct sub_0000000140587CC0_Object
{
    void* pKey;      // +0x00
    void* unk0x08;   // +0x08
    void* pValue;    // +0x10
};

struct sub_0000000140587CC0_Closure
{
    sub_0000000140587CC0_Object* pThis;
    void** ppValue;
};

struct Pool_14054AEA0;
struct Registry_14054AEA0
{
    Pool_14054AEA0& Assure();   // 0x000000014054AEA0
};
void sub_00000001405BDAA0(void** ppResult, sub_0000000140587CC0_Closure tClosure);   // 0x00000001405BDAA0

// 0x0000000140587CC0
void sub_0000000140587CC0(sub_0000000140587CC0_Object* pThis)
{
    void* pValue = pThis->pValue;
    void* pResult = (&((Registry_14054AEA0*)(pThis->pKey))->Assure());
    sub_00000001405BDAA0(&pResult, { pThis, &pValue });
}
