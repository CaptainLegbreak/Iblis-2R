// A callable's invoke: copies the captured object with its copy helper and hands it, with both arguments, to the
// captured target's handler.
struct Object_00000001410985D0
{
    unsigned long long nState;
    void* aData[4];
};

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0
void sub_000000014108E8E0(void* pTarget, void* pFirst, void* pSecond, Object_00000001410985D0* pObject);   // 0x000000014108E8E0

struct Callable_00000001410985D0
{
    void* pVtbl;
    void* pValue;                       // 0x08
    Object_00000001410985D0 tObject;           // 0x10
};

// 0x00000001410985D0
void sub_00000001410985D0(Callable_00000001410985D0* pThis, void* pFirst, void* pSecond)
{
    void* pTarget = pThis->pValue;
    Object_00000001410985D0 tCopy;
    tCopy.nState = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)&tCopy.nState, (Storage_14006E5A0*)&pThis->tObject.nState);
    sub_000000014108E8E0(pTarget, pFirst, pSecond, &tCopy);
}
