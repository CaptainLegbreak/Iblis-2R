typedef void (*Callback_1410E5E40)(void*, void*, void*);

struct Obj_1410E5E40
{
    char pad00[0x08];
    Callback_1410E5E40 pCallback;   // 0x08
    char pad10[0x08];
    void* pContext;                 // 0x18
};

// Tail-calls the object's callback with its context and the two dereferenced arguments.
// 0x00000001410E5E40
void sub_00000001410E5E40(Obj_1410E5E40* pThis, void** pArg2, void** pArg3)
{
    Callback_1410E5E40 pCallback = *(Callback_1410E5E40 volatile*)&pThis->pCallback;
    void* pContext = *(void* volatile*)&pThis->pContext;
    pCallback(pContext, *pArg2, *pArg3);
}
