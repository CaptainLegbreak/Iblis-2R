using U64 = unsigned long long;

struct CRITICAL_SECTION { char aData[0x28]; };
extern "C" __declspec(dllimport) void EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) int setsockopt(U64 nSocket, int nLevel, int nOption, const char* pValue, int nLength);
extern "C" __declspec(dllimport) int send(U64 nSocket, const char* pData, int nLength, int nFlags);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
extern "C" void __iso_volatile_store8(volatile char* pAddress, char nValue);
#pragma intrinsic(__iso_volatile_store8)
#pragma intrinsic(_InterlockedExchangeAdd)

struct Allocator;
struct AllocatorTable { void (*slot0)(); void* (*allocate)(Allocator*, U64, U64); };
struct Allocator { const AllocatorTable* table; };
struct IAllocator_415AEB00;
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RBNode_1400A60F0;
void sub_00000001400A60F0(RBNode_1400A60F0** ppRoot, RBNode_1400A60F0* pNode);   // 0x00000001400A60F0
struct TreeNode_1400A00B0;
TreeNode_1400A00B0* sub_00000001400A00B0(TreeNode_1400A00B0* pNode);   // 0x00000001400A00B0

extern unsigned long long g_0000000141C1C330;   // 0x0000000141C1C330

struct Connection_1407B15B0;

struct SetNode_1407B15B0
{
    SetNode_1407B15B0* pParent;             // 0x00
    SetNode_1407B15B0* pLeft;               // 0x08
    SetNode_1407B15B0* pRight;              // 0x10
    bool bBlack;                            // 0x18
    Connection_1407B15B0* pKey;             // 0x20
};

struct Set_1407B15B0
{
    SetNode_1407B15B0* pRoot;               // 0x00
    SetNode_1407B15B0* pLeftmost;           // 0x08
    SetNode_1407B15B0* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20
};

struct Connection_1407B15B0
{
    char aUnknown00[8];
    long volatile nRefCount;                // 0x08
    int nUnknown0C;
    int nState;                             // 0x10
    U64 nSocket;                            // 0x18
    char aUnknown20[0x279];
    bool bNoSocketOptions;                  // 0x299
    bool bRegistered;                       // 0x29A
};

struct Network_1407B15B0
{
    char aUnknown00[0x728];
    CRITICAL_SECTION tLock;                 // 0x728
    Set_1407B15B0 tConnections;             // 0x750
};

// Adds pKey to the set unless it is already there.
inline void Insert(Set_1407B15B0* pSet, Connection_1407B15B0* pKey)
{
    SetNode_1407B15B0* pParent = (SetNode_1407B15B0*)pSet;
    SetNode_1407B15B0** ppSlot;
    SetNode_1407B15B0* pNode = pSet->pRoot;
    if (pNode)
    {
        Connection_1407B15B0* pNodeKey;
        do
        {
            pNodeKey = pNode->pKey;
            pParent = pNode;
            pNode = pKey < pNodeKey ? pNode->pLeft : pNode->pRight;
        } while (pNode);
        if (pKey >= pNodeKey)
        {
            if (pKey <= pNodeKey)
                return;
            ppSlot = &pParent->pRight;
            goto Found;
        }
    }
    if (pParent != pSet->pLeftmost
        && ((SetNode_1407B15B0*)sub_00000001400A00B0((TreeNode_1400A00B0*)pParent))->pKey >= pKey)
        return;
    ppSlot = &pParent->pLeft;
Found:
    if (!ppSlot)
        return;
    Allocator* pAllocator = reinterpret_cast<Allocator*>(sub_0000000140B3AC60());
    auto allocate = pAllocator->table->allocate;
    SetNode_1407B15B0* pNew = (SetNode_1407B15B0*)allocate(pAllocator, sizeof(SetNode_1407B15B0), 0x10);
    pNew->pKey = pKey;
    ++pSet->nCount;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->bBlack = false;
    if (pParent == (SetNode_1407B15B0*)pSet)
    {
        pSet->pRoot = pNew;
        pSet->pLeftmost = pNew;
        pSet->pRightmost = pNew;
    }
    else
    {
        *ppSlot = pNew;
        if (pParent == pSet->pLeftmost && ppSlot == &pParent->pLeft)
            pSet->pLeftmost = pNew;
        if (pParent == pSet->pRightmost && ppSlot == &pParent->pRight)
            pSet->pRightmost = pNew;
    }
    sub_00000001400A60F0((RBNode_1400A60F0**)pSet, (RBNode_1400A60F0*)pNew);
}

// Registers a connection with the network: takes a reference, adds it to the connection set, sets its socket
// options and wakes the network thread.
// 0x00000001407B15B0
void sub_00000001407B15B0(Network_1407B15B0* pNetwork, Connection_1407B15B0* pConnection)
{
    CRITICAL_SECTION* pLock = &pNetwork->tLock;
    EnterCriticalSection(pLock);
    if (!pConnection->bRegistered)
    {
        _InterlockedExchangeAdd(&pConnection->nRefCount, 1);
        Insert(&pNetwork->tConnections, pConnection);
        __iso_volatile_store8((volatile char*)&pConnection->bRegistered, 1);
        int nValue;
        if (!pConnection->bNoSocketOptions && pConnection->nState == 0)
        {
            nValue = 1;
            setsockopt(pConnection->nSocket, 6, 1, (const char*)&nValue, 4);
            nValue = 1;
            setsockopt(pConnection->nSocket, 0xFFFF, 8, (const char*)&nValue, 4);
        }
        *(char*)&nValue = 1;
        send((*(U64*)&g_0000000141C1C330), (const char*)&nValue, 1, 0);
    }
    LeaveCriticalSection(pLock);
}
