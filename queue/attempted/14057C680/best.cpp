// 0x000000014057C680  create an entity: reuse the head of the free list, or append a new id
#include <cstring>
struct IAllocator_14053D7B0 { virtual void Slot0(); };
IAllocator_14053D7B0* sub_00000001406DC3E0();   // 0x00000001406DC3E0
struct Vector_1405A2EB0 { int* begin; int* end; int* capacity; };
void sub_000000014053E030(Vector_1405A2EB0*, int*, unsigned long long, unsigned long long);   // 0x000000014053E030
[[noreturn]] void sub_00000001401B4B70();   // 0x00000001401B4B70
// iblis: differs Verified body calls noreturn UCRT length-error throw with vector-too-long message; observed caller ends this failure arm with INT3. The annotation records actual non-returning behavior absent from the older declaration.

static inline int* EmplaceBack_14057C680(Vector_1405A2EB0* v, int nValue)
{
    int* pEnd = v->end;
    if (pEnd != v->capacity)
    {
        *pEnd = nValue;
        int* p = v->end;
        v->end = p + 1;
        return p;
    }
    unsigned long long nSize = pEnd - v->begin;
    if (nSize == 0xFFFFFFFFull)
        sub_00000001401B4B70();
    unsigned long long nNewSize = nSize + 1;
    unsigned long long nOldCapacity = v->capacity - v->begin;
    unsigned long long nNewCapacity = 0xFFFFFFFFull;
    if (nOldCapacity <= 0xFFFFFFFFull - nOldCapacity / 2)
    {
        nNewCapacity = nOldCapacity + nOldCapacity / 2;
        if (nNewCapacity < nNewSize)
            nNewCapacity = nNewSize;
    }
    IAllocator_14053D7B0* pAllocator = sub_00000001406DC3E0();
    int* pData = (int*)(*(void* (***)(IAllocator_14053D7B0*, unsigned long long, unsigned long long))pAllocator)[1](pAllocator, nNewCapacity * 4, 4);
    pData[nSize] = nValue;
    int* pNew = pData + nSize;
    if (pEnd == v->end)
        memcpy(pData, v->begin, (char*)v->end - (char*)v->begin);
    else
    {
        memcpy(pData, v->begin, (char*)pEnd - (char*)v->begin);
        memcpy(pNew + 1, pEnd, (char*)v->end - (char*)pEnd);
    }
    sub_000000014053E030(v, pData, nNewSize, nNewCapacity);
    return pNew;
}

struct Storage_14057C680
{
    char pad00[0x30];
    Vector_1405A2EB0 tPacked;               // 0x30
    char pad48[0x18];
    unsigned int nFreeList;                 // 0x60
};

// 0x000000014057C680
unsigned int sub_000000014057C680(Storage_14057C680* pStorage)
{
    unsigned int nFree = pStorage->nFreeList;
    if ((nFree & 0xFFFFF) == 0xFFFFF)
        return *EmplaceBack_14057C680(&pStorage->tPacked, (int)(pStorage->tPacked.end - pStorage->tPacked.begin));
    unsigned int nEntity = pStorage->tPacked.begin[nFree];
    pStorage->nFreeList = nEntity & 0xFFFFF;
    unsigned int nRecycled = (nEntity & 0xFFF00000) | nFree;
    pStorage->tPacked.begin[nFree] = nRecycled;
    return nRecycled;
}
