// iblis: std:c++17
// A render command target; slot 31 binds a run of handles at a stage.
struct Commands_1409176E0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30();
    virtual void Bind(void* pTarget, int nStage, int nFirst, int nCount, void** ppHandles);   // slot 31
};

struct Link_1404B95E0
{
    char pad0[0x10];
    Commands_1409176E0* pTarget;      // 0x10
};

struct Instance_14152C930
{
    char pad0[0x2DA0];
    Link_1404B95E0* pLink;              // 0x2DA0
    char pad2DC0[0x120A8 - 0x2DA8];
    void* pHandle120B8;                 // 0x120A8
    void* pHandle120C0;                 // 0x120B0
    char pad120C8[0x15E50 - 0x120B8];
    void* pHandle15E60;                 // 0x15E50
};

Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

extern void* g_0000000141E28CC8;   // 0x0000000141E28CC8

struct Pass_1409176E0
{
    char pad00[0x20];
    void* pTarget20;                    // 0x20
    void* pTarget28;                    // 0x28
};

struct Owner_1409176E0
{
    char pad00[0x10];
    Commands_1409176E0* pCommands;      // 0x10
};

// When the shared handle exists, binds the game's handles to the pass's two targets, then the shared handle
// through the owner's commands.
// 0x00000001409176E0
void sub_00000001409176E0(Pass_1409176E0* pPass, Owner_1409176E0* pOwner)
{
    if (!g_0000000141E28CC8)
        return;
    Instance_14152C930* pGame = sub_00000001407EA880();
    void* pTarget20 = pPass->pTarget20;
    {
        void* aHandles[2] =
        {
            pGame->pHandle120B8, pGame->pHandle120C0 };
        void* pTarget28 = pPass->pTarget28;
        void* pHandle = pGame->pHandle15E60;

        Link_1404B95E0* pLink = pGame->pLink;
        pLink->pTarget->Bind(pTarget20, 0, 0, 2, aHandles);
        pGame->pLink->pTarget->Bind(pTarget28, 0, 0, 1, &pHandle);
        void* pShared = g_0000000141E28CC8;
        pOwner->pCommands->Bind(pPass->pTarget20, 0, 3, 1, &pShared);
    }
}
