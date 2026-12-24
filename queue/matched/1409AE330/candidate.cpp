
#include <intrin.h>

struct Node_1409AE330;

struct Owner_1409AE330
{
	char pad0[0xE0];
	Node_1409AE330* volatile pFree;   // 0xE0
};

struct Node_1409AE330
{
	Node_1409AE330* pNext;            // 0x00
	Owner_1409AE330* pOwner;          // 0x08
	char pad10[0x20];
	void* pData;                      // 0x30
	char pad38[0x10];
	int bKeep;                        // 0x48
};

struct Queue_1409AE330
{
	Node_1409AE330* volatile* pStack;   // 0x00
	Node_1409AE330* pPending;           // 0x08
	Node_1409AE330* pCurrent;           // 0x10
};

static inline bool Cas_1409AE330(Node_1409AE330* volatile* pHead, Node_1409AE330*& pExpected, Node_1409AE330* pDesired)
{
	__int64 nExpected = (__int64)pExpected;
	__int64 nPrev = _InterlockedCompareExchange64((__int64 volatile*)pHead, (__int64)pDesired, nExpected);
	if (nPrev == nExpected)
		return true;
	pExpected = (Node_1409AE330*)nPrev;
	return false;
}

static inline void Push_1409AE330(Node_1409AE330* volatile* pHead, Node_1409AE330* pNode)
{
	Node_1409AE330* pOld = *pHead;
	do
	{
		pNode->pNext = pOld;
	} while (!Cas_1409AE330(pHead, pOld, pNode));
}

// 0x00000001409AE330
void sub_00000001409AE330(Queue_1409AE330* pThis)
{
	Node_1409AE330* pNode = pThis->pCurrent;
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
			Push_1409AE330(pThis->pStack, pNode);
		}
		else
		{
			pNode->pData = 0;
			Push_1409AE330(&pNode->pOwner->pFree, pNode);
		}
		pNode = pThis->pPending;
	} while (pNode);
}
