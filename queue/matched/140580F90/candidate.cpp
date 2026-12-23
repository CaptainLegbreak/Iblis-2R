// Runs a lookup on the object's key and hands the result to a callback that captures the object and its saved value.
struct sub_0000000140580F90_Object
{
    void* pKey;      // +0x00
    void* unk0x08;   // +0x08
    void* pValue;    // +0x10
};

struct sub_0000000140580F90_Closure
{
    sub_0000000140580F90_Object* pThis;
    void** ppValue;
};

struct Pool_140593130;
struct Registry_140593130
{
    Pool_140593130& Assure();   // 0x0000000140593130
};
void sub_00000001405BC940(void** ppResult, sub_0000000140580F90_Closure tClosure);   // 0x00000001405BC940

// 0x0000000140580F90
void sub_0000000140580F90(sub_0000000140580F90_Object* pThis)
{
    void* pValue = pThis->pValue;
    void* pResult = (&((Registry_140593130*)(pThis->pKey))->Assure());
    sub_00000001405BC940(&pResult, { pThis, &pValue });
}
