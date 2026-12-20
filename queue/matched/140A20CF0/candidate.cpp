#include <atomic>
extern "C" void __iso_volatile_store64(volatile long long*, long long);
#pragma intrinsic(__iso_volatile_store64)

struct Entry{unsigned long long index;};
struct Slice{char* data;Entry* entry;};
struct Allocator;
struct AllocatorTable{void(*slot0)();void*(*allocate)(Allocator*,unsigned long long,unsigned long long);};
struct Allocator{const AllocatorTable*table;};
struct StreamPage;
struct Arena{char prefix[0x30];Allocator* pAllocator;char pad38[0x40];unsigned nAlignment;char pad7C[0x3C];char* first;char* second;char padC8[0x18];std::atomic<StreamPage*> pFree;char padE8[0x10];unsigned stride;};
struct StreamPage{StreamPage* pNext;Arena* pOwner;Slice tFirst;Slice tSecond;unsigned long long nReserved;unsigned long long nPad38;unsigned nIndex;unsigned nSize;unsigned nUsed;};
bool sub_0000000140A20BA0(Arena* self,unsigned index,Slice* first,Slice* second,void* context); // 0x0000000140A20BA0

static __forceinline void PushFree(Arena* self, StreamPage* pPage)
{
    StreamPage* pHead = self->pFree.load(std::memory_order_relaxed);
    do
    {
        pPage->pNext = pHead;
    } while (!self->pFree.compare_exchange_weak(pHead, pPage));
}

// 0x0000000140A20CF0
StreamPage* sub_0000000140A20CF0(Arena* self, unsigned nSize)
{
    unsigned nAligned = nSize - 1 + self->nAlignment;
    nAligned -= nAligned % self->nAlignment;
    StreamPage* pList = self->pFree;
    StreamPage* pPage;
    do
    {
        if (!pList)
            goto Allocate;
    } while (!self->pFree.compare_exchange_weak(pList, nullptr));
    {
        StreamPage* pEmpty = nullptr;
        pPage = nullptr;
        do
        {
            StreamPage* pCur = pList;
            pList = pCur->pNext;
            __iso_volatile_store64((volatile long long*)&pCur->pNext, 0);
            StreamPage* pRelease = pCur;
            if (pCur->nSize == 0)
            {
                pRelease = pEmpty;
                pEmpty = pCur;
            }
            else if (pCur->nSize >= nAligned && (!pPage || pPage->nSize > pCur->nSize))
            {
                pRelease = pPage;
                pPage = pCur;
            }
            if (pRelease)
                PushFree(self, pRelease);
        } while (pList);
        if (!pPage)
        {
            pPage = pEmpty;
            if (pPage)
                goto Fill;
        }
        else
        {
            if (pEmpty)
                PushFree(self, pEmpty);
            goto Done;
        }
    }
Allocate:
    {
        pPage = (StreamPage*)self->pAllocator->table->allocate(self->pAllocator, 0x50, 0x10);
        Slice tFirst = {};
        Slice tSecond = {};
        pPage->pOwner = self;
        pPage->tFirst = tFirst;
        pPage->nReserved = 0;
        pPage->tSecond = tSecond;
        pPage->nSize = 0;
    }
Fill:
    if (!sub_0000000140A20BA0(self, nAligned, &pPage->tFirst, &pPage->tSecond, (void*)"DescriptorMemoryStreamPage"))
    {
        PushFree(self, pPage);
        return nullptr;
    }
    pPage->nIndex = (unsigned)(pPage->tFirst.data - self->first) / self->stride;
    pPage->nSize = nAligned;
Done:
    pPage->nUsed = 0;
    return pPage;
}
