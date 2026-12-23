// Runs a lookup on the object's key and hands the result to a callback that captures the object and its saved value.
struct sub_0000000140587680_Object
{
    void* pKey;      // +0x00
    void* unk0x08;   // +0x08
    void* pValue;    // +0x10
};

struct sub_0000000140587680_Closure
{
    sub_0000000140587680_Object* pThis;
    void** ppValue;
};

struct Pool_1405922D0;
struct Registry_1405922D0
{
    Pool_1405922D0& sub_000000014058F5A0();   // 0x000000014058F5A0
};
void sub_00000001405BD5D0(void** ppResult, sub_0000000140587680_Closure tClosure);   // 0x00000001405BD5D0

// 0x0000000140587680
void sub_0000000140587680(sub_0000000140587680_Object* pThis)
{
    void* pValue = pThis->pValue;
    void* pResult = (&((Registry_1405922D0*)(pThis->pKey))->sub_000000014058F5A0());
    sub_00000001405BD5D0(&pResult, { pThis, &pValue });
}
