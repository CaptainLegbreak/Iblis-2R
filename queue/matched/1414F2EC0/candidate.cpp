struct State_1414F2EC0 { char pad[0x12]; bool bA; bool bB; };
struct Obj_1414F2EC0 { char pad[0x18]; State_1414F2EC0* pState; };

// 0x00000001414F2EC0
void sub_00000001414F2EC0(Obj_1414F2EC0* pThis)
{
    pThis->pState->bB = false;
    pThis->pState->bA = false;
}
