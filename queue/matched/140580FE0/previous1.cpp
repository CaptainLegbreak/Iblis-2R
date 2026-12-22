// Runs a lookup on the object's key and hands the result to a callback that captures the object and its saved value.
struct sub_0000000140580FE0_Object
{
    void* pKey;      // +0x00
    void* unk0x08;   // +0x08
    void* pValue;    // +0x10
};

struct sub_0000000140580FE0_Closure
{
    sub_0000000140580FE0_Object* pThis;
    void** ppValue;
};

void* sub_000000014058D370(void* pKey);   // 0x000000014058D370
void sub_00000001405BCB80(void** ppResult, sub_0000000140580FE0_Closure tClosure);   // 0x00000001405BCB80

// 0x0000000140580FE0
void sub_0000000140580FE0(sub_0000000140580FE0_Object* pThis)
{
    void* pValue = pThis->pValue;
    void* pResult = sub_000000014058D370(pThis->pKey);
    sub_00000001405BCB80(&pResult, { pThis, &pValue });
}
