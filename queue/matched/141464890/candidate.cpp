struct State_141464890 { char pad[0x12]; bool bA; bool bB; };
struct Obj_141464890 { char pad[0x18]; State_141464890* pState; };

// 0x0000000141464890
void sub_0000000141464890(Obj_141464890* pThis)
{
    pThis->pState->bB = false;
    pThis->pState->bA = false;
}
