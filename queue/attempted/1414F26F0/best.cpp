int sub_00000001414DDBA0();   // 0x00000001414DDBA0
void sub_00000001414F10D0(void* pObj, void* pArg2, void* pArg3);   // 0x00000001414F10D0
bool sub_00000001414F2970(void* pThis, void* pArg2, void* pArg3, void* pArg4, bool bArg5, void* pArg6);   // 0x00000001414F2970

struct State_1414F26F0
{
    char pad0[0x10];
    bool b10;
    char pad1[2];
    bool b13;
};

struct Obj_1414F26F0
{
    char pad0[0x18];
    State_1414F26F0* pState;
    void* p20;
};

// 0x00000001414F26F0
bool sub_00000001414F26F0(Obj_1414F26F0* pThis, void* pArg2, void* pArg3, void* pArg4, void* pArg5)
{
    if (sub_00000001414DDBA0())
        sub_00000001414DDBA0();

    State_1414F26F0* pState = pThis->pState;
    if (!pState->b10 && pState->b13)
    {
        return sub_00000001414F2970(pThis, pArg2, pArg3, pArg4, false, pArg5);
    }

    sub_00000001414F10D0(pThis->p20, pArg2, pArg3);
    if (sub_00000001414DDBA0())
        sub_00000001414DDBA0();
    return false;
}
