int sub_000000014144F570();   // 0x000000014144F570

struct State_141464020
{
    char pad00[0x10];
    bool b10;          // 0x10
    char pad11[2];
    bool b13;          // 0x13
};

struct Object_141464020;
struct Tag_141464020
{
};
bool sub_0000000141464340(Object_141464020* pObject, void* pA, void* pB, void* pC, Tag_141464020 tTag, void* pD);   // 0x0000000141464340
void sub_0000000141462AA0(void* pTarget, void* pA, void* pB);   // 0x0000000141462AA0

struct Object_141464020
{
    char pad00[0x18];
    State_141464020* pState;   // 0x18
    void* pTarget;             // 0x20
};

// Hands the request to 0x141464340 when the state is not set but its +0x13 flag is; otherwise passes the first two
// arguments to the target's handler (0x141462AA0) and returns false.
// 0x0000000141464020
bool sub_0000000141464020(Object_141464020* pObject, void* pA, void* pB, void* pC)
{
    if (sub_000000014144F570())
        sub_000000014144F570();
    State_141464020* pState = pObject->pState;
    bool bFlag = pState->b10;
    if (!bFlag && pState->b13)
        return sub_0000000141464340(pObject, pA, pB, pC, *(Tag_141464020*)&bFlag, 0);
    if (sub_000000014144F570())
        sub_000000014144F570();
    sub_0000000141462AA0(pObject->pTarget, pA, pB);
    return false;
}
