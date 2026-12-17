#include <atomic>
#include <intrin.h>
struct Task_7C1620;
struct Callable_7C1620{virtual void Destroy(unsigned int);virtual bool Invoke(Task_7C1620**);};
struct Allocator_7C1620{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Link_7C1620{Link_7C1620*next,*previous;void Unlink(){if(next){previous->next=next;next->previous=previous;}previous=nullptr;next=nullptr;}};
struct Task_7C1620{virtual void Destroy(unsigned int);Allocator_7C1620*allocator;Callable_7C1620*callable;char storage[0x10];short refs;std::atomic<unsigned char>state;unsigned char flags;char pad2C[4];Link_7C1620 link;void Clear(){auto function=callable;if(function){function->Destroy(0);if(callable!=(Callable_7C1620*)storage)allocator->Free(callable);callable=nullptr;}}};
struct Queue_7C1620{char pad0[0x10];std::atomic<void*>lock;Link_7C1620 heads[3];};
struct Global_1407C14D0;
Global_1407C14D0*sub_00000001407C14D0(); // 0x00000001407C14D0
inline void Acquire_7C1620(Queue_7C1620*q){while(q->lock.exchange(&q->lock,std::memory_order_acquire)){do{_mm_pause();}while(q->lock.load(std::memory_order_relaxed));}}
inline void Release_7C1620(Task_7C1620*task){if(_InterlockedExchangeAdd16(&task->refs,-1)==1){task->Destroy(0);auto pool=(Allocator_7C1620*)((char*)sub_00000001407C14D0()+0x1a8);pool->Free(task);}}
// non-original: physical integer address owner recovery retains the observed nullable intrusive-owner check.
// Non-original inferred queued-task execution: actual list ownership retention/removal, callback lifetime, state publication and pool release. First ABI RCX slot is unused; queue/minimum/mask are observed in RDX/R8D/R9B.
// 0x00000001407C1620
bool sub_00000001407C1620(void*,Queue_7C1620*q,int minimum,unsigned char mask){Acquire_7C1620(q);Task_7C1620*task=nullptr;for(long long priority=2;priority>=minimum;--priority){auto head=&q->heads[priority];for(auto link=head->next;link!=head;link=link->next){if(*reinterpret_cast<unsigned char*>((unsigned long long)link-5)&mask){task=reinterpret_cast<Task_7C1620*>((unsigned long long)link-0x30);goto found;}}}q->lock.store(nullptr,std::memory_order_release);return false;
found:if(task)_InterlockedExchangeAdd16(&task->refs,1);task->link.Unlink();_InterlockedExchangeAdd16(&task->refs,-1);q->lock.store(nullptr,std::memory_order_release);auto arg=task;bool success=task->callable->Invoke(&arg);task->Clear();task->state.exchange(success?1:2,std::memory_order_seq_cst);Release_7C1620(task);return true;}

