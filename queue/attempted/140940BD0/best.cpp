// Adds a command for this pass to a command list and fills in its pass-specific fields; false when the list gave no slot.
extern int g_0000000141D38140;   // 0x0000000141D38140

struct Block_140940BD0
{
    int aValues[6];
};

struct Span_140940BD0
{
    void* pData;
    int nCount;

    Span_140940BD0(void* p, int n) : pData(p), nCount(n) {}
};

struct Command_140940BD0
{
    int n00;                                // 0x00
    int n04;
    void* pOwner;                           // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;
    Block_140940BD0 t1C;                    // 0x1C
    int n34;                                // 0x34
    int n38;                                // 0x38
    int n3C;
    int n40;
    int n44;
    Span_140940BD0 t48;                     // 0x48
    Span_140940BD0 t58;                     // 0x58
};

struct CommandList_140940BD0
{
    Command_140940BD0* pData;               // 0x00
    unsigned int nCount;                    // 0x08
};

int* sub_000000014093F9D0(CommandList_140940BD0* pList, int* pResult);   // 0x000000014093F9D0

struct Pass_140940BD0
{
    char pad0000[0x270];
    void* p270;                             // 0x270
    int n278;
    int n27C;
    void* p280;
    int n288;
    char pad28C[0x8C];
    int n318;                               // 0x318
    int n31C;
    Block_140940BD0 t320;
    char pad338[0x114];
    int n44C;                               // 0x44c
    int n450;
};

// 0x0000000140940BD0
bool sub_0000000140940BD0(Pass_140940BD0* pPass, CommandList_140940BD0* pList)
{
    int nSlot;
    if (*sub_000000014093F9D0(pList, &nSlot) == g_0000000141D38140)
        return false;
    Command_140940BD0* pCommand = &pList->pData[pList->nCount - 1];
    pCommand->pOwner = pPass;
    pCommand->n10 = pPass->n318;
    pCommand->t1C = pPass->t320;
    pCommand->t48 = Span_140940BD0(pPass->p270, pPass->n278);
    pCommand->t58 = Span_140940BD0(pPass->p280, pPass->n288);
    pCommand->n14 = pPass->n31C;
    pCommand->n34 = pPass->n44C;
    pCommand->n38 = pPass->n450;
    return true;
}
