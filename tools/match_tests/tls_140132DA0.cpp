// iblis: tls:exe
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator_140B3AC60 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x00000001405DB460
    void* Allocate(unsigned long long nSize, unsigned long long nAlign) override;   // 0x0000000140B3AB00
    void Slot2() override;   // 0x0000000140B3AB40
    void Slot3() override;   // 0x0000000140B3ABB0
    void Free(void* pMemory) override;   // 0x0000000140B3ABF0
    virtual void Slot5();   // 0x0000000140B3AC30
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler lays the block behind the guard out at the end, where the retail build's profile kept it in place.
// The footer stands in a namespace here, because under both plain names the compiler takes that block for one that hardly
// ever runs and moves it to the end.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern IAllocator_415AEB00* g_0000000141FA3C08;   // 0x0000000141FA3C08
extern int g_0000000141FA3C10;   // 0x0000000141FA3C10
extern DefaultAllocator_140B3AC60 g_0000000141FA3C18;   // 0x0000000141FA3C18

// The body of 0x140B3AC60, which the link built into this function: the process allocator, made on first use.
__forceinline IAllocator_415AEB00* GetAllocator()
{
    if (g_0000000141FA3C10 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141FA3C10);
        if (g_0000000141FA3C10 == -1)
        {
            g_0000000141FA3C08 = new (&g_0000000141FA3C18) DefaultAllocator_140B3AC60();
            crt::_Init_thread_footer(&g_0000000141FA3C10);
        }
    }
    return g_0000000141FA3C08;
}

struct Node_140111680
{
    void* p00;                              // 0x00
    Node_140111680* pNext;                  // 0x08
};

struct List_140111680
{
    Node_140111680* pHead;                  // 0x00
};

// Frees a singly linked list and its head.
// 0x0000000140111680
void sub_0000000140111680(List_140111680* pList)
{
    if (!pList)
        return;
    for (Node_140111680* pNode = pList->pHead; pNode;)
    {
        Node_140111680* pNext = pNode->pNext;
        GetAllocator()->Free(pNode);
        pNode = pNext;
    }
    sub_0000000140B3AC60()->Free(pList);
}
