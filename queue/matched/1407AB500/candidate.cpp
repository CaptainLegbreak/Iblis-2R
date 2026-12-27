// The Debug build's source for this function (Iblis-2R-Debug 0x142A29550) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <string.h>
#include <new>
struct Rel_Place {};
__forceinline void* operator new(unsigned long long, Rel_Place, void* p) { return p; }
__forceinline void operator delete(void*, Rel_Place, void*) {}
namespace dbg_1403361E0 {
static __forceinline void Call_memset(void* a0, void* a1, void* a2) { memset((void*)a0, (int)(unsigned long long)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline void sub_00000001403361E0(void* dst, void* count)
{
    Call_memset(dst, nullptr, count);
}

}
namespace dbg_1403453F0 {
extern void* g_0000000145B90A30[];

static __forceinline void** sub_00000001403453F0(void** pThis)
{
    *pThis = g_0000000145B90A30;
    return pThis;
}

}
namespace dbg_1436E8A00 {
struct sub_00000001436E8A00_Base
{
    void* pVTable;                                   // +0x00

    __forceinline sub_00000001436E8A00_Base() { dbg_1403453F0::sub_00000001403453F0((void**)this); }
};

extern void* g_0000000148249340[];

struct sub_00000001436E8A00_Object : sub_00000001436E8A00_Base
{
    sub_00000001436E8A00_Object();
};

__forceinline sub_00000001436E8A00_Object::sub_00000001436E8A00_Object()
{
    pVTable = g_0000000148249340;
}

}
namespace dbg_1436E8960 {
struct Allocator_1436E8960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator_1436E8960 : Allocator_1436E8960
{
    __forceinline DefaultAllocator_1436E8960() { new (Rel_Place(), (void*)this) dbg_1436E8A00::sub_00000001436E8A00_Object(); }
};

extern DefaultAllocator_1436E8960 g_000000014B07C1F0;

namespace bc {
Allocator_1436E8960* AllocatorInstance();
}

static __forceinline Allocator_1436E8960* bc::AllocatorInstance()
{
    static Allocator_1436E8960* s_pAllocator = new (&g_000000014B07C1F0) DefaultAllocator_1436E8960();
    return s_pAllocator;
}

}
namespace dbg_1403465E0 {
typedef void (*Fn_1403465E0)(void*, void*);
struct Object_1403465E0;
struct Object_1403465E0_1;
struct Object_1403465E0_1
{
    char _unk0x00[0x20];
    Fn_1403465E0 p20;                       // 0x20
};
struct Object_1403465E0
{
    void* p00;                              // 0x00
    char _unk0x08[0x8];
    int n10;                                // 0x10
};
struct IAllocator_415AEB00
{
    Object_1403465E0_1* pVtbl;              // 0x00
};

static __forceinline void* sub_00000001403361E0(void* a0, void* a1) { dbg_1403361E0::sub_00000001403361E0((void*)a0, (void*)a1); return (void*)0; }
class bc
{
public:
    static __forceinline IAllocator_415AEB00* AllocatorInstance() { return (IAllocator_415AEB00*)dbg_1436E8960::bc::AllocatorInstance(); }
};

static __forceinline void* sub_00000001403465E0(Object_1403465E0* pArg1)
{
    if (pArg1->n10 == 3 && pArg1->p00)
    {
        IAllocator_415AEB00* pLocal1 = bc::AllocatorInstance();
        Fn_1403465E0 pLocal2 = pLocal1->pVtbl->p20;
        void* pLocal3 = pArg1->p00;
        pLocal2(pLocal1, pLocal3);
    }
    return sub_00000001403361E0(pArg1, (void*)24);
}

}
extern "C" __declspec(dllimport) int __stdcall htonl(int);
struct Object_1403465E0;
struct Object_142A29550;
struct Object_142A29550
{
    int n00;                            // 0x00
    char _unk0x04[0xC];
    int n10;                            // 0x10
};

static __forceinline void* sub_00000001403465E0(Object_1403465E0* a0) { return (void*)dbg_1403465E0::sub_00000001403465E0((dbg_1403465E0::Object_1403465E0*)a0); }

// 0x00000001407AB500
void sub_00000001407AB500(Object_142A29550* pArg1)
{
    switch (pArg1->n10)
    {
    case 3:
        break;
    case 0:
        sub_00000001403465E0((Object_1403465E0*)pArg1);
        return;
        int nLocal1;
    case 1:
    {
        nLocal1 = pArg1->n00;
        sub_00000001403465E0((Object_1403465E0*)pArg1);
        if (nLocal1)
        {
            pArg1->n10 = 1;
            pArg1->n00 = nLocal1;
        }
        break;
    }
    case 2:
    {
        int nLocal2 = 0;
        for (; nLocal2 < 10; ++nLocal2)
        {
            if (((unsigned char*)pArg1)[nLocal2])
            {
                return;
            }
        }
        nLocal1 = ((unsigned char*)pArg1)[12] << 24 | ((unsigned char*)pArg1)[13] << 16 | ((unsigned char*)pArg1)[14] << 8 | ((unsigned char*)pArg1)[15];
        switch (((unsigned char*)pArg1)[10] << 8 | ((unsigned char*)pArg1)[11])
        {
        case 0:
        case 65535:
        {
            if (nLocal1 == 1)
            {
                nLocal1 = 0x7F000001;
            }
            else
            {
                if (!nLocal1)
                {
                    nLocal1 = 0;
                }
            }
            sub_00000001403465E0((Object_1403465E0*)pArg1);
            pArg1->n10 = 1;
            pArg1->n00 = htonl(nLocal1);
        }
        }
    }
    }
}
