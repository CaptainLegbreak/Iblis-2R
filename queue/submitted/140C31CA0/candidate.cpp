// 0x0000000140C31CA0  hands an object a large state block through its third virtual slot: the caller's block when
// one is given, otherwise a default one built on the stack, initialised and torn down around the call. Returns the
// object's int at +0x08.

struct sub_0000000140C31CA0_State
{
    char aData[0xEBC0];
};

struct sub_0000000140C31CA0_Object;
struct sub_0000000140C31CA0_ObjectVtbl
{
    void* pfnSlot0;
    void* pfnSlot1;
    void (*pfnApply)(sub_0000000140C31CA0_Object* pThis, sub_0000000140C31CA0_State* pState);   // 0x10
};
struct sub_0000000140C31CA0_Object
{
    sub_0000000140C31CA0_ObjectVtbl* pVtbl;   // 0x00
    int nValue;                               // 0x08
};

void sub_0000000140C08940(sub_0000000140C31CA0_State* pState);   // 0x0000000140C08940
void sub_0000000140C06A90(sub_0000000140C31CA0_State* pState);   // 0x0000000140C06A90

// 0x0000000140C31CA0
int sub_0000000140C31CA0(sub_0000000140C31CA0_Object* pObject, sub_0000000140C31CA0_State* pState)
{
    if (pState)
    {
        pObject->pVtbl->pfnApply(pObject, pState);
    }
    else
    {
        sub_0000000140C31CA0_State tState;
        sub_0000000140C08940(&tState);
        pObject->pVtbl->pfnApply(pObject, &tState);
        sub_0000000140C06A90(&tState);
    }
    return pObject->nValue;
}
