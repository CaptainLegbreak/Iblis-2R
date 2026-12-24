extern "C" long _InterlockedCompareExchange(long volatile* pTarget, long nExchange, long nComparand);
extern "C" long _InterlockedExchange(long volatile* pTarget, long nValue);
extern "C" void _mm_pause(void);
#pragma intrinsic(_InterlockedCompareExchange)
#pragma intrinsic(_InterlockedExchange)
#pragma intrinsic(_mm_pause)

struct Node_141321B40
{
	Node_141321B40* pNext;   // +0x00
};

struct FreeList_141321B40
{
	Node_141321B40* pHead;   // +0x00
	volatile long nLock;     // +0x08

	Node_141321B40* Pop();
};

// 0x0000000141321B40
Node_141321B40* FreeList_141321B40::Pop()
{
	while (_InterlockedCompareExchange(&nLock, 1, 0) != 0)
		_mm_pause();

	Node_141321B40* pNode = pHead;
	if (pNode)
	{
		pHead = pNode->pNext;
		pNode->pNext = nullptr;
	}

	_InterlockedExchange(&nLock, 0);
	return pNode;
}
