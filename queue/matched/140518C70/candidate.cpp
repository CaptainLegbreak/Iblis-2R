// Runs a lookup on the object's key and hands the result to a callback that captures the object and its saved value.
struct sub_0000000140518C70_Object
{
    void* pKey;      // +0x00
    void* unk0x08;   // +0x08
    void* pValue;    // +0x10
};

struct sub_0000000140518C70_Closure
{
    sub_0000000140518C70_Object* pThis;
    void** ppValue;
};

struct Pool_140523940;
struct Registry_140523940
{
    Pool_140523940& sub_0000000140520BD0();   // 0x0000000140520BD0
};
void sub_000000014054EB00(void** ppResult, sub_0000000140518C70_Closure tClosure);   // 0x000000014054EB00

// 0x0000000140518C70
void sub_0000000140518C70(sub_0000000140518C70_Object* pThis)
{
    void* pValue = pThis->pValue;
    void* pResult = (&((Registry_140523940*)(pThis->pKey))->sub_0000000140520BD0());
    sub_000000014054EB00(&pResult, { pThis, &pValue });
}
