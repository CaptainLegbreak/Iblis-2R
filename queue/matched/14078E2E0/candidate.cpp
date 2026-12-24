extern "C" long _InterlockedExchangeAdd(volatile long*,long);
extern "C" long _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedExchangeAdd,_InterlockedIncrement)
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
struct Task_14078E2E0 { virtual void Slot0(); virtual void Destroy(); volatile long nRefs; char unkC[0x14]; Task_14078E2E0* pNext; };
struct Ref_14078E2E0 { Task_14078E2E0* pTask; Ref_14078E2E0(Task_14078E2E0* p):pTask(p){if(pTask)_InterlockedIncrement(&pTask->nRefs);} ~Ref_14078E2E0(){if(pTask && _InterlockedExchangeAdd(&pTask->nRefs,-1)==1)pTask->Destroy();} };
struct Queue_14078E2E0 { char unk0[0x38]; Task_14078E2E0* pTail; Task_14078E2E0* volatile pHead; volatile long nCount; char unk4C[4]; char lock[0x28]; void sub_000000014078E2E0(Task_14078E2E0*); };
struct Lock_14078E2E0 { _RTL_CRITICAL_SECTION* pLock; Lock_14078E2E0(_RTL_CRITICAL_SECTION* p):pLock(p){EnterCriticalSection(pLock);} ~Lock_14078E2E0(){LeaveCriticalSection(pLock);} };
// 0x000000014078E2E0
void Queue_14078E2E0::sub_000000014078E2E0(Task_14078E2E0* pTask)
{
 Queue_14078E2E0* pQueue=this;
 Ref_14078E2E0 hold(pTask);
 _InterlockedIncrement(&pTask->nRefs);
 { Lock_14078E2E0 lock((_RTL_CRITICAL_SECTION*)pQueue->lock);
 if(!pQueue->pHead) pQueue->pHead=pTask; else pQueue->pTail->pNext=pTask;
 pQueue->pTail=pTask;
 }
 _InterlockedExchangeAdd(&pQueue->nCount,1);
}


