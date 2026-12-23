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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RBNode_1400BD060;
void sub_00000001400BD060(RBNode_1400BD060** ppRoot, RBNode_1400BD060* pNode);   // 0x00000001400BD060
struct TreeNode_1400B0EC0;
TreeNode_1400B0EC0* sub_00000001400B0EC0(TreeNode_1400B0EC0* pNode);   // 0x00000001400B0EC0

extern unsigned long long g_0000000141D0B570;   // 0x0000000141D0B570

struct Connection_1408226D0;

struct SetNode_1408226D0
{
    SetNode_1408226D0* pParent;             // 0x00
    SetNode_1408226D0* pLeft;               // 0x08
    SetNode_1408226D0* pRight;              // 0x10
    bool bBlack;                            // 0x18
    Connection_1408226D0* pKey;             // 0x20
};

struct Set_1408226D0
{
    SetNode_1408226D0* pRoot;               // 0x00
    SetNode_1408226D0* pLeftmost;           // 0x08
    SetNode_1408226D0* pRightmost;          // 0x10
    U64 nUnknown18;
    U64 nCount;                             // 0x20
};

struct Connection_1408226D0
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

struct Network_1408226D0
{
    char aUnknown00[0x728];
    CRITICAL_SECTION tLock;                 // 0x728
    Set_1408226D0 tConnections;             // 0x750
};

// Adds pKey to the set unless it is already there.
inline void Insert(Set_1408226D0* pSet, Connection_1408226D0* pKey)
{
    SetNode_1408226D0* pParent = (SetNode_1408226D0*)pSet;
    SetNode_1408226D0** ppSlot;
    SetNode_1408226D0* pNode = pSet->pRoot;
    if (pNode)
    {
        Connection_1408226D0* pNodeKey;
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
        && ((SetNode_1408226D0*)sub_00000001400B0EC0((TreeNode_1400B0EC0*)pParent))->pKey >= pKey)
        return;
    ppSlot = &pParent->pLeft;
Found:
    if (!ppSlot)
        return;
    Allocator* pAllocator = reinterpret_cast<Allocator*>(sub_0000000140BB4BD0());
    auto allocate = pAllocator->table->allocate;
    SetNode_1408226D0* pNew = (SetNode_1408226D0*)allocate(pAllocator, sizeof(SetNode_1408226D0), 0x10);
    pNew->pKey = pKey;
    ++pSet->nCount;
    pNew->pParent = pParent;
    pNew->pLeft = nullptr;
    pNew->pRight = nullptr;
    pNew->bBlack = false;
    if (pParent == (SetNode_1408226D0*)pSet)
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
    sub_00000001400BD060((RBNode_1400BD060**)pSet, (RBNode_1400BD060*)pNew);
}

// Registers a connection with the network: takes a reference, adds it to the connection set, sets its socket
// options and wakes the network thread.
// 0x00000001408226D0
void sub_00000001408226D0(Network_1408226D0* pNetwork, Connection_1408226D0* pConnection)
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
        send((*(U64*)&g_0000000141D0B570), (const char*)&nValue, 1, 0);
    }
    LeaveCriticalSection(pLock);
}
