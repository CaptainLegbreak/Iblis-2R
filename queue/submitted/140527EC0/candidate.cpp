struct Target_140527EC0
{
    virtual void Slot(void* pArgument) = 0;
};

struct Link_140527EC0
{
    char pad0[0x10];
    void** pTarget;      // 0x10
    void* pArgument;     // 0x18
};

struct Game_140527EC0
{
    char pad0[0x2DB8];
    Link_140527EC0* pLink;   // 0x2DB8
    char pad2DC0[0xEEE8 - 0x2DC0];
    int nSelected;           // 0xEEE8
};

struct Interface_140527EC0
{
    char pad[0x3E0];
    void (*pfNotify)(void* pTarget, void* pArgument);   // 0x3E0
};

Game_140527EC0* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs the other callers ignore the result; this one uses the game pointer it returns in rax

// 0x0000000140527EC0
bool sub_0000000140527EC0()
{
    Game_140527EC0* pGame = sub_000000014085BA30();
    Link_140527EC0* pLink = pGame->pLink;
    void** pTarget = pLink->pTarget;
    ((Interface_140527EC0*)*pTarget)->pfNotify(pTarget, pLink->pArgument);
    pGame->nSelected = -1;
    return false;
}
