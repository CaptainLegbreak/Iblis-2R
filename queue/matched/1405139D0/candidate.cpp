// Runs a lookup on the object's key and hands the result to a callback that captures the object and its saved value.
struct sub_00000001405139D0_Object
{
    void* pKey;      // +0x00
    void* unk0x08;   // +0x08
    void* pValue;    // +0x10
};

struct sub_00000001405139D0_Closure
{
    sub_00000001405139D0_Object* pThis;
    void** ppValue;
};

struct Pool_140534FA0;
struct Registry_140534FA0
{
    Pool_140534FA0& Assure();   // 0x0000000140534FA0
};
void sub_000000014054E760(void** ppResult, sub_00000001405139D0_Closure tClosure);   // 0x000000014054E760

// 0x00000001405139D0
void sub_00000001405139D0(sub_00000001405139D0_Object* pThis)
{
    void* pValue = pThis->pValue;
    void* pResult = (&((Registry_140534FA0*)(pThis->pKey))->Assure());
    sub_000000014054E760(&pResult, { pThis, &pValue });
}
