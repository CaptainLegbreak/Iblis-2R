int sub_000000014144F570();   // 0x000000014144F570
void sub_0000000141462AA0(void* pObj, void* pArg2, void* pArg3);   // 0x0000000141462AA0
bool sub_0000000141464340(void* pThis, void* pArg2, void* pArg3, void* pArg4, bool bArg5, void* pArg6);   // 0x0000000141464340

struct State_1414640C0
{
    char pad0[0x10];
    bool b10;
    char pad1[2];
    bool b13;
};

struct Obj_1414640C0
{
    char pad0[0x18];
    State_1414640C0* pState;
    void* p20;
};

// 0x00000001414640C0
bool sub_00000001414640C0(Obj_1414640C0* pThis, void* pArg2, void* pArg3, void* pArg4, void* pArg5)
{
    if (sub_000000014144F570())
        sub_000000014144F570();

    State_1414640C0* pState = pThis->pState;
    if (!pState->b10 && pState->b13)
    {
        return sub_0000000141464340(pThis, pArg2, pArg3, pArg4, false, pArg5);
    }

    sub_0000000141462AA0(pThis->p20, pArg2, pArg3);
    if (sub_000000014144F570())
        sub_000000014144F570();
    return false;
}
