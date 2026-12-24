// Runs a lookup on the object's key and hands the result to a callback that captures the object and its saved value.
struct sub_00000001405125D0_Object
{
    void* pKey;      // +0x00
    void* unk0x08;   // +0x08
    void* pValue;    // +0x10
};

struct sub_00000001405125D0_Closure
{
    sub_00000001405125D0_Object* pThis;
    void** ppValue;
};

struct Pool_14051E9A0;
struct Registry_14051E9A0
{
    Pool_14051E9A0& Assure();   // 0x000000014051E9A0
};
void sub_000000014054E0B0(void** ppResult, sub_00000001405125D0_Closure tClosure);   // 0x000000014054E0B0

// 0x00000001405125D0
void sub_00000001405125D0(sub_00000001405125D0_Object* pThis)
{
    void* pValue = pThis->pValue;
    void* pResult = (&((Registry_14051E9A0*)(pThis->pKey))->Assure());
    sub_000000014054E0B0(&pResult, { pThis, &pValue });
}
