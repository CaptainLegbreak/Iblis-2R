struct CRITICAL_SECTION_140822BE0
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_140822BE0* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_140822BE0* pCriticalSection);
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RBNode_140820CD0
{
    RBNode_140820CD0* pParent;      // 0x00
    RBNode_140820CD0* pLeft;        // 0x08
    RBNode_140820CD0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct RBTree_140820740
{
    RBNode_140820CD0* pRoot;                // 0x00
    RBNode_140820CD0* pLeftmost;            // 0x08
    RBNode_140820CD0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};

RBNode_140820CD0* sub_0000000140820740(RBTree_140820740* pTree, RBNode_140820CD0* pZ);   // 0x0000000140820740
// iblis: differs the erase returns the next node (its verified source), and this set is keyed by connection pointer

struct Connection_140822BE0
{
    virtual void Slot0();
    virtual void Release();

    long volatile nRefCount;        // 0x08
    char unk0x0C[0x29A - 0x0C];
    bool bInSet;                    // 0x29A
};

struct ConnectionNode_140822BE0 : RBNode_140820CD0
{
    Connection_140822BE0* pKey;     // 0x20
};

struct ConnectionSet_140822BE0
{
    char unk0x000[0x728];
    CRITICAL_SECTION_140822BE0 tLock;       // 0x728
    RBTree_140820740 tConnections;          // 0x750
};

extern unsigned long long g_0000000141D0B570;   // 0x0000000141D0B570

inline void WakeSocketThread_140822BE0()
{
    const char nWake = 1;
    send(g_0000000141D0B570, &nWake, 1, 0);
}

// Removes a connection from the set under its lock (waking the socket thread with a one-byte send) and drops the
// reference the set held.
// 0x0000000140822BE0
void sub_0000000140822BE0_RemoveConnection(ConnectionSet_140822BE0* pThis, Connection_140822BE0* pConnection)
{
    EnterCriticalSection(&pThis->tLock);

    WakeSocketThread_140822BE0();

    if (pConnection->bInSet)
    {
        RBNode_140820CD0* pEnd = (RBNode_140820CD0*)&pThis->tConnections;
        RBNode_140820CD0* pFound = pEnd;
        RBNode_140820CD0* pNode = pThis->tConnections.pRoot;
        while (pNode)
        {
            if (!(((ConnectionNode_140822BE0*)pNode)->pKey < pConnection))
            {
                pFound = pNode;
                pNode = pNode->pLeft;
            }
            else
            {
                pNode = pNode->pRight;
            }
        }

        if (pFound == pEnd || pConnection < ((ConnectionNode_140822BE0*)pFound)->pKey)
        {
            pFound = pEnd;
        }

        sub_0000000140820740(&pThis->tConnections, pFound);

        pConnection->bInSet = false;
        if (_InterlockedExchangeAdd(&pConnection->nRefCount, -1) == 1)
        {
            pConnection->Release();
        }
    }

    LeaveCriticalSection(&pThis->tLock);
}
