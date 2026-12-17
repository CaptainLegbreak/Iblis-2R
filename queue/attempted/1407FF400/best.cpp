extern "C" long _InterlockedExchangeAdd(volatile long*,long);
extern "C" long _InterlockedIncrement(volatile long*);
#pragma intrinsic(_InterlockedExchangeAdd,_InterlockedIncrement)
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
struct Task_1407FF400 { virtual void Slot0(); virtual void Destroy(); volatile long nRefs; char unkC[0x14]; Task_1407FF400* pNext; };
struct Ref_1407FF400 { Task_1407FF400* pTask; Ref_1407FF400(Task_1407FF400* p):pTask(p){if(pTask)_InterlockedIncrement(&pTask->nRefs);} ~Ref_1407FF400(){if(pTask && _InterlockedExchangeAdd(&pTask->nRefs,-1)==1)pTask->Destroy();} };
struct Queue_1407FF400 { char unk0[0x38]; Task_1407FF400* pTail; Task_1407FF400* volatile pHead; volatile long nCount; char unk4C[4]; char lock[0x28]; void sub_00000001407FF400(Task_1407FF400*); };
struct Lock_1407FF400 { _RTL_CRITICAL_SECTION* pLock; Lock_1407FF400(_RTL_CRITICAL_SECTION* p):pLock(p){EnterCriticalSection(pLock);} ~Lock_1407FF400(){LeaveCriticalSection(pLock);} };
// 0x00000001407FF400
void Queue_1407FF400::sub_00000001407FF400(Task_1407FF400* pTask)
{
 Queue_1407FF400* pQueue=this;
 Ref_1407FF400 hold(pTask);
 _InterlockedIncrement(&pTask->nRefs);
 { Lock_1407FF400 lock((_RTL_CRITICAL_SECTION*)pQueue->lock);
 if(!pQueue->pHead) pQueue->pHead=pTask; else pQueue->pTail->pNext=pTask;
 pQueue->pTail=pTask;
 }
 _InterlockedExchangeAdd(&pQueue->nCount,1);
}


