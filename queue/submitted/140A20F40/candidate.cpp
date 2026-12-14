extern "C" __int64 _InterlockedCompareExchange64(__int64 volatile* pDest, __int64 nExchange, __int64 nComparand);
#pragma intrinsic(_InterlockedCompareExchange64)

struct Node_140A20F40;

struct Owner_140A20F40
{
	char pad0[0xE0];
	Node_140A20F40* volatile pFree;   // 0xE0
};

struct Node_140A20F40
{
	Node_140A20F40* pNext;            // 0x00
	Owner_140A20F40* pOwner;          // 0x08
	char pad10[0x20];
	void* pData;                      // 0x30
	char pad38[0x10];
	int bKeep;                        // 0x48
};

struct Queue_140A20F40
{
	Node_140A20F40* volatile* pStack;   // 0x00
	Node_140A20F40* pPending;           // 0x08
	Node_140A20F40* pCurrent;           // 0x10
};

static inline bool Cas_140A20F40(Node_140A20F40* volatile* pHead, Node_140A20F40*& pExpected, Node_140A20F40* pDesired)
{
	__int64 nExpected = (__int64)pExpected;
	__int64 nPrev = _InterlockedCompareExchange64((__int64 volatile*)pHead, (__int64)pDesired, nExpected);
	if (nPrev == nExpected)
		return true;
	pExpected = (Node_140A20F40*)nPrev;
	return false;
}

static inline void Push_140A20F40(Node_140A20F40* volatile* pHead, Node_140A20F40* pNode)
{
	Node_140A20F40* pOld = *pHead;
	do
	{
		pNode->pNext = pOld;
	} while (!Cas_140A20F40(pHead, pOld, pNode));
}

// 0x0000000140A20F40
void sub_0000000140A20F40(Queue_140A20F40* pThis)
{
	Node_140A20F40* pNode = pThis->pCurrent;
	if (pNode)
	{
		pNode->pNext = pThis->pPending;
		pThis->pPending = pNode;
	}
	else if (!pThis->pPending)
	{
		return;
	}
	else
	{
		pNode = pThis->pPending;
	}
	do
	{
		pThis->pPending = pNode->pNext;
		pNode->pNext = 0;
		if (pNode->bKeep && pNode->pData)
		{
			Push_140A20F40(pThis->pStack, pNode);
		}
		else
		{
			pNode->pData = 0;
			Push_140A20F40(&pNode->pOwner->pFree, pNode);
		}
		pNode = pThis->pPending;
	} while (pNode);
}
