struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
struct Node{Node*next,*prev;};
struct Task{char unknown[0x30];void*firstHandle;void*secondHandle;Node node;__forceinline static void operator delete(void*memory){auto allocator=GetAllocator();if(memory)allocator->Free(memory);}};
// Non-original explicit scalar deleting-destructor view; real static operator-delete contract/observedtwohandles andintrusivenode.
// 0x0000000140B69390
Task* sub_0000000140B69390(Task*self,unsigned flags)
{self->node.prev->next=self->node.next;self->node.next->prev=self->node.prev;self->node.prev=&self->node;self->node.next=&self->node;if(self->secondHandle!=reinterpret_cast<void*>(-1ll)){CloseHandle(self->secondHandle);self->secondHandle=reinterpret_cast<void*>(-1ll);}if(self->firstHandle!=reinterpret_cast<void*>(-1ll)){CloseHandle(self->firstHandle);self->firstHandle=reinterpret_cast<void*>(-1ll);}if(flags&1)Task::operator delete(self);return self;}


