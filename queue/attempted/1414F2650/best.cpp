int sub_00000001414DDBA0();   // 0x00000001414DDBA0

struct State_1414F2650
{
    char pad00[0x10];
    bool b10;          // 0x10
    char pad11[2];
    bool b13;          // 0x13
};

struct Object_1414F2650;
struct Tag_1414F2650
{
};
bool sub_00000001414F2970(Object_1414F2650* pObject, void* pA, void* pB, void* pC, Tag_1414F2650 tTag, void* pD);   // 0x00000001414F2970
void sub_00000001414F10D0(void* pTarget, void* pA, void* pB);   // 0x00000001414F10D0

struct Object_1414F2650
{
    char pad00[0x18];
    State_1414F2650* pState;   // 0x18
    void* pTarget;             // 0x20
};

// Hands the request to 0x1414F2970 when the state is not set but its +0x13 flag is; otherwise passes the first two
// arguments to the target's handler (0x1414F10D0) and returns false.
// 0x00000001414F2650
bool sub_00000001414F2650(Object_1414F2650* pObject, void* pA, void* pB, void* pC)
{
    if (sub_00000001414DDBA0())
        sub_00000001414DDBA0();
    State_1414F2650* pState = pObject->pState;
    bool bFlag = pState->b10;
    if (!bFlag && pState->b13)
        return sub_00000001414F2970(pObject, pA, pB, pC, *(Tag_1414F2650*)&bFlag, 0);
    if (sub_00000001414DDBA0())
        sub_00000001414DDBA0();
    sub_00000001414F10D0(pObject->pTarget, pA, pB);
    return false;
}
