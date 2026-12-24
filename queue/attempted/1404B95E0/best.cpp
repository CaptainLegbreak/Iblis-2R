struct Target_1404B95E0
{
    virtual void Slot(void* pArgument) = 0;
};

struct Link_1404B95E0
{
    char pad0[0x10];
    void** pTarget;      // 0x10
    void* pArgument;     // 0x18
};

struct Game_1404B95E0
{
    char pad0[0x2DB8];
    Link_1404B95E0* pLink;   // 0x2DB8
    char pad2DC0[0xEEE8 - 0x2DC0];
    int nSelected;           // 0xEEE8
};

struct Interface_1404B95E0
{
    char pad[0x3E0];
    void (*pfNotify)(void* pTarget, void* pArgument);   // 0x3E0
};

Game_1404B95E0* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs the other callers ignore the result; this one uses the game pointer it returns in rax

// 0x00000001404B95E0
bool sub_00000001404B95E0()
{
    Game_1404B95E0* pGame = sub_00000001407EA880();
    Link_1404B95E0* pLink = pGame->pLink;
    void** pTarget = pLink->pTarget;
    ((Interface_1404B95E0*)*pTarget)->pfNotify(pTarget, pLink->pArgument);
    pGame->nSelected = -1;
    return false;
}
