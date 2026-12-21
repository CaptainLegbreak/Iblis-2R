
extern "C" unsigned char _InterlockedCompareExchange128(long long volatile*,long long,long long,long long*);
#pragma intrinsic(_InterlockedCompareExchange128)
struct Node_140C0C2C0{Node_140C0C2C0*pNext;};
struct __declspec(align(16)) Head_140C0C2C0{Node_140C0C2C0*pTop;long long nTag;};
namespace
{
// The verified lock-free push, kept in this unit for its register knowledge too.
inline Head_140C0C2C0 Load_140C0C2C0(Head_140C0C2C0* pHead)
{
    Head_140C0C2C0 tHead = {};
    _InterlockedCompareExchange128((long long volatile*)pHead, 0, 0, (long long*)&tHead.pTop);
    return tHead;
}

// 0x0000000140C0C2C0
__declspec(noinline) void sub_0000000140C0C2C0(Head_140C0C2C0* pHead, Node_140C0C2C0* pNode)
{
    Head_140C0C2C0 tOld = Load_140C0C2C0(pHead);
    do
    {
        pNode->pNext = tOld.pTop;
    } while (!_InterlockedCompareExchange128((long long volatile*)pHead, tOld.nTag + 1, (long long)pNode, (long long*)&tOld.pTop));
}
}
// Actual verified C0C2C0 atomic snapshot body; compound memory is accessed only through the documented16-byte intrinsic, not by mis-typed C++ field reads.
static inline Head_140C0C2C0 Load_1346940(Head_140C0C2C0*p){Head_140C0C2C0 value={};_InterlockedCompareExchange128((long long volatile*)p,0,0,(long long*)&value.pTop);return value;}
struct Snapshot_1346940{Node_140C0C2C0*pTop;long long nTag;};
static inline Snapshot_1346940 LoadPlain_1346940(Head_140C0C2C0*p){Snapshot_1346940 value={};_InterlockedCompareExchange128((long long volatile*)p,0,0,(long long*)&value.pTop);return value;}
struct __declspec(align(16)) QueueNode_1346940:Node_140C0C2C0{long long nextTag;unsigned long long value;};
struct Queue_1346940{Head_140C0C2C0 tail,head;char unknown20[0x10];Head_140C0C2C0 freeHead;};
static inline long long NextTag_1346940(long long tag){return static_cast<long long>(static_cast<unsigned long long>(tag)+1);}
// non-original physical stamped queue/payload view. The actual node prefix is aligned for cmpxchg16b, payload is the observed8-byte value at10. Unknown queue interval20..2f is neither initialized nor used.
namespace
{
// The verified callee, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x0000000141346940
__declspec(noinline) bool sub_0000000141346940(Queue_1346940*self,unsigned long long*out){for(;;){auto head=Load_1346940(&self->head);auto expectedHead=head;auto tail=Load_1346940(&self->tail);auto expectedTail=tail;auto next=LoadPlain_1346940(reinterpret_cast<Head_140C0C2C0*>(head.pTop));auto check=LoadPlain_1346940(&self->head);if(head.nTag!=check.nTag || head.pTop!=check.pTop)continue;if(head.pTop==tail.pTop){if(!next.pTop)return false;_InterlockedCompareExchange128((long long volatile*)&self->tail,NextTag_1346940(tail.nTag),(long long)next.pTop,(long long*)&expectedTail.pTop);continue;}*out=static_cast<QueueNode_1346940*>(next.pTop)->value;if(_InterlockedCompareExchange128((long long volatile*)&self->head,NextTag_1346940(head.nTag),(long long)next.pTop,(long long*)&expectedHead.pTop)){if(expectedHead.pTop)sub_0000000140C0C2C0(&self->freeHead,expectedHead.pTop);return true;}}}
}

void sub_0000000140C0AF10(void* pMember);   // 0x0000000140C0AF10
// iblis: differs the queue only knows the member at 0x20 as raw storage; the pool type it belongs to is not modelled here

// Drains the queue, hands the dummy head node back to the free list, then destroys the member at 0x20.
// 0x0000000141346740
void sub_0000000141346740(Queue_1346940* self)
{
    unsigned long long nItem;
    while (sub_0000000141346940(self, &nItem))
        ;
    auto head = LoadPlain_1346940(&self->head);
    if (head.pTop)
        sub_0000000140C0C2C0(&self->freeHead, head.pTop);
    sub_0000000140C0AF10(self->unknown20);
}
