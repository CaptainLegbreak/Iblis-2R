typedef void (*Callback_14116A2F0)(void*, void*, void*);

struct Obj_14116A2F0
{
    char pad00[0x08];
    Callback_14116A2F0 pCallback;   // 0x08
    char pad10[0x08];
    void* pContext;                 // 0x18
};

// Tail-calls the object's callback with its context and the two dereferenced arguments.
// 0x000000014116A2F0
void sub_000000014116A2F0(Obj_14116A2F0* pThis, void** pArg2, void** pArg3)
{
    Callback_14116A2F0 pCallback = *(Callback_14116A2F0 volatile*)&pThis->pCallback;
    void* pContext = *(void* volatile*)&pThis->pContext;
    pCallback(pContext, *pArg2, *pArg3);
}
