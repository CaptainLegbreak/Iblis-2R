#include <intrin.h>
typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_0000000141805898[];   // 0x0000000141805898

struct sub_00000001413BFAE0Obj{const void*pVTable;char*pData;unsigned long long nCount;long long nCapacity;char aInline[16];void*p30,*p38,*p40;sub_00000001413BFAE0Obj(){nCount=0;/* Non-original compiler boundary retains observed count initialization before table publication. */_ReadWriteBarrier();pVTable=g_0000000141805898;nCapacity=(long long)0x800000000000000FULL;pData=aInline;*pData=0;p30=0;p38=0;p40=0;}};
struct Owner{char unknown[0x30];unsigned flags;char gap34[0x2C];sub_00000001413BFAE0Obj*child;};
// Inferred lazy child getter using complete verified72B object constructor.
// 0x00000001413BE600
sub_00000001413BFAE0Obj* sub_00000001413BE600(Owner*self){self->flags|=32;if(!self->child){auto memory=GetAllocator()->Allocate(sizeof(sub_00000001413BFAE0Obj),16);self->child=memory?new(memory)sub_00000001413BFAE0Obj():nullptr;}return self->child;}

