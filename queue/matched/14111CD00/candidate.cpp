// A callable's invoke: copies the captured object with its copy helper and hands it, with both arguments, to the
// captured target's handler.
struct Object_000000014111CD00
{
    unsigned long long nState;
    void* aData[4];
};

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0
void sub_0000000141112C80(void* pTarget, void* pFirst, void* pSecond, Object_000000014111CD00* pObject);   // 0x0000000141112C80

struct Callable_000000014111CD00
{
    void* pVtbl;
    void* pValue;                       // 0x08
    Object_000000014111CD00 tObject;           // 0x10
};

// 0x000000014111CD00
void sub_000000014111CD00(Callable_000000014111CD00* pThis, void* pFirst, void* pSecond)
{
    void* pTarget = pThis->pValue;
    Object_000000014111CD00 tCopy;
    tCopy.nState = 1;
    sub_00000001400781C0((Storage_1400781C0*)&tCopy.nState, (Storage_1400781C0*)&pThis->tObject.nState);
    sub_0000000141112C80(pTarget, pFirst, pSecond, &tCopy);
}
