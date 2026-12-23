// Runs a lookup on the object's key and hands the result to a callback that captures the object and its saved value.
struct sub_00000001405823E0_Object
{
    void* pKey;      // +0x00
    void* unk0x08;   // +0x08
    void* pValue;    // +0x10
};

struct sub_00000001405823E0_Closure
{
    sub_00000001405823E0_Object* pThis;
    void** ppValue;
};

struct Pool_1405A38D0;
struct Registry_1405A38D0
{
    Pool_1405A38D0& Assure();   // 0x00000001405A38D0
};
void sub_00000001405BD230(void** ppResult, sub_00000001405823E0_Closure tClosure);   // 0x00000001405BD230

// 0x00000001405823E0
void sub_00000001405823E0(sub_00000001405823E0_Object* pThis)
{
    void* pValue = pThis->pValue;
    void* pResult = (&((Registry_1405A38D0*)(pThis->pKey))->Assure());
    sub_00000001405BD230(&pResult, { pThis, &pValue });
}
