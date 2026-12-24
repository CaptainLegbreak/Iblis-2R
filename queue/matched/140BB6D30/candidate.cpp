// 0x0000000140BB6D30  hands an object a large state block through its third virtual slot: the caller's block when
// one is given, otherwise a default one built on the stack, initialised and torn down around the call. Returns the
// object's int at +0x08.

struct sub_0000000140BB6D30_State
{
    char aData[0xEBC0];
};

struct sub_0000000140BB6D30_Object;
struct sub_0000000140BB6D30_ObjectVtbl
{
    void* pfnSlot0;
    void* pfnSlot1;
    void (*pfnApply)(sub_0000000140BB6D30_Object* pThis, sub_0000000140BB6D30_State* pState);   // 0x10
};
struct sub_0000000140BB6D30_Object
{
    sub_0000000140BB6D30_ObjectVtbl* pVtbl;   // 0x00
    int nValue;                               // 0x08
};

void sub_0000000140B8DC70(sub_0000000140BB6D30_State* pState);   // 0x0000000140B8DC70
void sub_0000000140B8BF70(sub_0000000140BB6D30_State* pState);   // 0x0000000140B8BF70

// 0x0000000140BB6D30
int sub_0000000140BB6D30(sub_0000000140BB6D30_Object* pObject, sub_0000000140BB6D30_State* pState)
{
    if (pState)
    {
        pObject->pVtbl->pfnApply(pObject, pState);
    }
    else
    {
        sub_0000000140BB6D30_State tState;
        sub_0000000140B8DC70(&tState);
        pObject->pVtbl->pfnApply(pObject, &tState);
        sub_0000000140B8BF70(&tState);
    }
    return pObject->nValue;
}
