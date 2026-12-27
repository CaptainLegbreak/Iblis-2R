// The Debug build's source for this function (Iblis-2R-Debug 0x142A299D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <string.h>
namespace dbg_1403361E0 {
static __forceinline void Call_memset(void* a0, void* a1, void* a2) { memset((void*)a0, (int)(unsigned long long)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline void sub_00000001403361E0(void* dst, void* count)
{
    Call_memset(dst, nullptr, count);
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
    static IAllocator_415AEB00* AllocatorInstance();   // 0x0000000140B3AC60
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
namespace dbg_140345910 {
struct UNIT;

static __forceinline UNIT* sub_00000001403465E0(UNIT* a0) { return (UNIT*)dbg_1403465E0::sub_00000001403465E0((dbg_1403465E0::Object_1403465E0*)a0); }

static __forceinline UNIT* sub_0000000140345910(UNIT* pUnit)
{
    return sub_00000001403465E0(pUnit);
}

}
namespace dbg_142A29200 {
static __forceinline void* sub_00000001403361E0(void* a0, void* a1) { dbg_1403361E0::sub_00000001403361E0((void*)a0, (void*)a1); return (void*)0; }
struct Value_1407AB440;
Value_1407AB440* sub_00000001407AB440(Value_1407AB440*, Value_1407AB440 const*);   // 0x00000001407AB440
static __forceinline void* Call_sub_00000001407AB440(void* a0, void* a1) { return (void*)sub_00000001407AB440((Value_1407AB440*)a0, (Value_1407AB440 const*)a1); }

static __forceinline void* sub_0000000142A29200(void* pArg1, void* pArg2)
{
    sub_00000001403361E0(pArg1, (void*)24);
    Call_sub_00000001407AB440(pArg1, pArg2);
    return pArg1;
}

}
namespace dbg_142A29B60 {
struct Object_142A29B60;
struct Object_142A29B60
{
    char _unk0x00[0x10];
    int n10;                                // 0x10
};

static __forceinline bool sub_0000000142A29B60(Object_142A29B60* pArg1)
{
    return pArg1->n10 == 1;
}

}
extern "C" __declspec(dllimport) int __stdcall ntohl(int);
struct Object_142A29B60;
struct Object_142A299D0;
struct Object_142A299D0_1;
struct Object_142A299D0
{
    int n00;                            // 0x00
    char _unk0x04[0xC];
    int n10;                            // 0x10
};
struct Object_142A299D0_1
{
    void* _unk0x00[3];
};

static __forceinline void* sub_0000000140345910(void* a0) { return (void*)dbg_140345910::sub_0000000140345910((dbg_140345910::UNIT*)a0); }
static __forceinline void* sub_0000000142A29200(void* a0, void* a1) { return (void*)dbg_142A29200::sub_0000000142A29200((void*)a0, (void*)a1); }
struct Value_1407AB440;
void Normalize(Value_1407AB440*);   // 0x00000001407AB500
static __forceinline void Call_Normalize(void* a0) { Normalize((Value_1407AB440*)a0); }
static __forceinline bool sub_0000000142A29B60(Object_142A29B60* a0) { return dbg_142A29B60::sub_0000000142A29B60((dbg_142A29B60::Object_142A29B60*)a0); }

// 0x00000001407AB5D0
bool sub_00000001407AB5D0(Object_142A299D0* pArg1)
{
    bool nLocal1 = 0;
    switch (pArg1->n10)
    {
    case 0:
    case 3:
    {
        nLocal1 = 0;
        break;
    }
    case 1:
    {
        nLocal1 = ntohl(pArg1->n00) == 0x7F000001;
        break;
    }
    case 2:
    {
            Object_142A299D0_1 tLocal2;
        sub_0000000142A29200(&tLocal2, pArg1);
        Call_Normalize(&tLocal2);
        if (sub_0000000142A29B60((Object_142A29B60*)(&tLocal2)))
        {
            nLocal1 = sub_00000001407AB5D0((Object_142A299D0*)(&tLocal2));
        }
        sub_0000000140345910(&tLocal2);
    }
    }
    return (bool)nLocal1;
}
