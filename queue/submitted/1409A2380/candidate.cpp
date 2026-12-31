#include <new>
struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct BufferDesc_140890160
{
    BufferDesc_140890160() : nType(0), nFlags(0x1007), nReserved(0), nSize(0), nStride(0) {}

    unsigned char nType;                    // 0x00
    unsigned int nFlags;                    // 0x04
    unsigned int nReserved;                 // 0x08
    unsigned int nSize;                     // 0x0C
    unsigned int nStride;                   // 0x10
};
struct Status_140890160
{
    bool bFailed;
    int nCode;
};
struct Allocator_140890160
{
    virtual void Free(void* pMemory);
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct Device_140890160
{
    virtual void Vf00();
    virtual void Vf08();
    virtual Status_140890160 CreateBuffer(const BufferDesc_140890160* pDesc, unsigned char nUsage, unsigned long long* pHandle);
    virtual void Vf18();
    virtual void Vf20();
    virtual void Vf28();
    virtual void Vf30();
    virtual void Vf38();
    virtual void Vf40();
    virtual void Vf48();
    virtual void Vf50();
    virtual void Vf58();
    virtual void Vf60();
    virtual char* Map(unsigned long long hHandle, unsigned int nFirst, unsigned int nCount);

    void* pContext;                         // 0x08
    Allocator_140890160* pAllocator;        // 0x10
};
struct Link_00000001409A2310
{
    Link_00000001409A2310* pNext;
    Link_00000001409A2310* pPrev;
    Link_00000001409A2310() { Reset(); } __forceinline void Reset() { pNext = this; pPrev = this; }
};
struct Lists_00000001409A2310;
void sub_00000001409A2310(Lists_00000001409A2310* pLists, Link_00000001409A2310* pLink);   // 0x00000001409A2310
struct Node_1409A2380 : Link_00000001409A2310
{
    unsigned long long handle = 0;              // 0x10
    unsigned int used;                      // 0x18
    unsigned int padding;                   // 0x1C
    char* mapped;                           // 0x20
    Node_1409A2380() : Link_00000001409A2310() { handle = 0; mapped = nullptr; used = 0; padding = 0; }
};
struct Context_1409A2380
{
    _RTL_SRWLOCK lock;                      // 0x00
    Device_140890160* device;               // 0x08
    Link_00000001409A2310 freeList;         // 0x10
    unsigned int freeCount;                 // 0x20
    char unknown24[0x60 - 0x24];
    unsigned int capacity;                  // 0x60
    unsigned int allocated;                 // 0x64

    __forceinline bool Take(Node_1409A2380*& node)
    {
        AcquireSRWLockExclusive(&lock);
        node = (Node_1409A2380*)freeList.pNext;
        if (node != &freeList)
        {
            node->pPrev->pNext = node->pNext;
            node->pNext->pPrev = node->pPrev;
            node->pPrev = node;
            node->pNext = node;
            --freeCount;
        }
        else
        {
            BufferDesc_140890160 tDesc;
            tDesc.nSize = capacity;
            unsigned long long handle;
            if (device->CreateBuffer(&tDesc, 9, &handle).bFailed)
            {
                ReleaseSRWLockExclusive(&lock);
                return false;
            }
            node = new (device->pAllocator->Alloc(sizeof(Node_1409A2380), 8)) Node_1409A2380;
            node->handle = handle;
            node->mapped = device->Map(handle, 0, 0);
            ++allocated;
        }
        node->used = 0;
        ReleaseSRWLockExclusive(&lock);
        return true;
    }
};
struct Slice_1409A2380
{
    unsigned long long handle;              // 0x00
    char* data;                             // 0x08
    unsigned int offset;                    // 0x10
    unsigned int size;                      // 0x14
};
struct Owner_1409A2380
{
    Context_1409A2380* context;             // 0x00
    Node_1409A2380* current;                // 0x08
    Slice_1409A2380 Allocate(unsigned int size, unsigned int alignment, unsigned int nUnused);
};

// The last argument is never read; the callers still pass one.
// 0x00000001409A2380
Slice_1409A2380 Owner_1409A2380::Allocate(unsigned int size, unsigned int alignment, unsigned int nUnused)
{
    Node_1409A2380* node = current;
    Context_1409A2380* const pContext = context;
    unsigned int offset;
    if (node)
    {
        const unsigned int nEnd = node->used + alignment - 1;
        offset = nEnd - nEnd % alignment;
    }
    if (!node || (size > 0 ? size : 0) + offset > pContext->capacity)
    {
        if (!pContext->Take(node))
        {
            Slice_1409A2380 tEmpty;
            tEmpty.handle = 0;
            tEmpty.data = nullptr;
            tEmpty.offset = 0;
            tEmpty.size = 0;
            return tEmpty;
        }
        if (current)
            sub_00000001409A2310((Lists_00000001409A2310*)context, current);
        current = node;
        offset = 0;
    }
    Slice_1409A2380 tSlice;
    tSlice.offset = offset;
    node->used = offset + size;
    tSlice.handle = node->handle;
    tSlice.data = node->mapped + offset;
    tSlice.size = size;
    return tSlice;
}
