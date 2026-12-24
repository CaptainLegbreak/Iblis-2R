struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Node_1402A14E0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    Node_1402A14E0* pNext;                  // 0x10
    void* p18;                              // 0x18
    int n20;                                // 0x20
    int n24;                                // 0x24
    unsigned int bFlag : 1;                 // 0x28
    unsigned int nUnused28 : 31;
    int n2C;                                // 0x2C
};

struct Owner_1402A14E0
{
    char unk0x00[0x58];
    Node_1402A14E0* pNodes;                 // 0x58
};

struct sub_0000000140B4D810_Object;

void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60
extern sub_0000000140B4D810_Object g_0000000141D26390;   // 0x0000000141D26390
extern _RTL_SRWLOCK g_0000000141D26428;   // 0x0000000141D26428

// 0x00000001402A14E0
void sub_00000001402A14E0(void* pUnused, Owner_1402A14E0* pOwner, int nArg08, int nArg24, int nArg04)
{
    AcquireSRWLockExclusive(&g_0000000141D26428);
    Node_1402A14E0* pNode = (Node_1402A14E0*)sub_0000000140B4DC60(&g_0000000141D26390);
    ReleaseSRWLockExclusive(&g_0000000141D26428);
    *pNode = {};
    pNode->n20 = 2;
    pNode->n04 = nArg04;
    pNode->n08 = nArg08;
    pNode->n00 = 0;
    pNode->pNext = nullptr;
    pNode->bFlag = 1;
    pNode->n24 = nArg24;
    pNode->pNext = pOwner->pNodes;
    pOwner->pNodes = pNode;
}
