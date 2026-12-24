struct CRITICAL_SECTION_1407B1AC0
{
    char aData[0x28];
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION_1407B1AC0* pCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION_1407B1AC0* pCriticalSection);
extern "C" __declspec(dllimport) int __stdcall send(unsigned long long nSocket, const char* pBuffer, int nLength, int nFlags);

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct RBNode_1407AFBB0
{
    RBNode_1407AFBB0* pParent;      // 0x00
    RBNode_1407AFBB0* pLeft;        // 0x08
    RBNode_1407AFBB0* pRight;       // 0x10
    char nColor;                    // 0x18 (0 red, 1 black)
};

struct RBTree_1407AF620
{
    RBNode_1407AFBB0* pRoot;                // 0x00
    RBNode_1407AFBB0* pLeftmost;            // 0x08
    RBNode_1407AFBB0* pRightmost;           // 0x10
    void* unk18;                            // 0x18
    unsigned long long nCount;              // 0x20
};

RBNode_1407AFBB0* sub_00000001407AF620(RBTree_1407AF620* pTree, RBNode_1407AFBB0* pZ);   // 0x00000001407AF620
// iblis: differs the erase returns the next node (its verified source), and this set is keyed by connection pointer

struct Connection_1407B1AC0
{
    virtual void Slot0();
    virtual void Release();

    long volatile nRefCount;        // 0x08
    char unk0x0C[0x29A - 0x0C];
    bool bInSet;                    // 0x29A
};

struct ConnectionNode_1407B1AC0 : RBNode_1407AFBB0
{
    Connection_1407B1AC0* pKey;     // 0x20
};

struct ConnectionSet_1407B1AC0
{
    char unk0x000[0x728];
    CRITICAL_SECTION_1407B1AC0 tLock;       // 0x728
    RBTree_1407AF620 tConnections;          // 0x750
};

extern unsigned long long g_0000000141C1C330;   // 0x0000000141C1C330

inline void WakeSocketThread_1407B1AC0()
{
    const char nWake = 1;
    send(g_0000000141C1C330, &nWake, 1, 0);
}

// Removes a connection from the set under its lock (waking the socket thread with a one-byte send) and drops the
// reference the set held.
// 0x00000001407B1AC0
void sub_00000001407B1AC0_RemoveConnection(ConnectionSet_1407B1AC0* pThis, Connection_1407B1AC0* pConnection)
{
    EnterCriticalSection(&pThis->tLock);

    WakeSocketThread_1407B1AC0();

    if (pConnection->bInSet)
    {
        RBNode_1407AFBB0* pEnd = (RBNode_1407AFBB0*)&pThis->tConnections;
        RBNode_1407AFBB0* pFound = pEnd;
        RBNode_1407AFBB0* pNode = pThis->tConnections.pRoot;
        while (pNode)
        {
            if (!(((ConnectionNode_1407B1AC0*)pNode)->pKey < pConnection))
            {
                pFound = pNode;
                pNode = pNode->pLeft;
            }
            else
            {
                pNode = pNode->pRight;
            }
        }

        if (pFound == pEnd || pConnection < ((ConnectionNode_1407B1AC0*)pFound)->pKey)
        {
            pFound = pEnd;
        }

        sub_00000001407AF620(&pThis->tConnections, pFound);

        pConnection->bInSet = false;
        if (_InterlockedExchangeAdd(&pConnection->nRefCount, -1) == 1)
        {
            pConnection->Release();
        }
    }

    LeaveCriticalSection(&pThis->tLock);
}
