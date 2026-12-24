// Runs a lookup on the object's key and hands the result to a callback that captures the object and its saved value.
struct sub_0000000140512580_Object
{
    void* pKey;      // +0x00
    void* unk0x08;   // +0x08
    void* pValue;    // +0x10
};

struct sub_0000000140512580_Closure
{
    sub_0000000140512580_Object* pThis;
    void** ppValue;
};

struct Pool_1405247A0;
struct Registry_1405247A0
{
    Pool_1405247A0& Assure();   // 0x00000001405247A0
};
void sub_000000014054DE70(void** ppResult, sub_0000000140512580_Closure tClosure);   // 0x000000014054DE70

// 0x0000000140512580
void sub_0000000140512580(sub_0000000140512580_Object* pThis)
{
    void* pValue = pThis->pValue;
    void* pResult = (&((Registry_1405247A0*)(pThis->pKey))->Assure());
    sub_000000014054DE70(&pResult, { pThis, &pValue });
}
