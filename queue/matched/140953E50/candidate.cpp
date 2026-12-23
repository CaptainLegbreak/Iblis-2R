// 0x0000000140953E50  validates the request, then asks the owner's shared service (held through an
// intrusive reference) to look up the key's index and apply it.
#include <atomic>
#include <intrin.h>

#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pObject, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;         // 0x0000000141DE7278
void sub_00000001407E3030(void**);   // 0x00000001407E3030

struct Service_140953B10;
int* sub_0000000140F058C0(Service_140953B10* pService, int* pIndex, const void* pKey);   // 0x0000000140F058C0
bool sub_0000000140F059B0(Service_140953B10* pService, int nIndex, int nMode, void* pExtra); // 0x0000000140F059B0

struct Service_140953B10
{
    virtual void Destruct(int nFlags);
    long volatile nRefs; // 0x08
};

struct ServiceRef_140953E50
{
    Service_140953B10* p;
    ServiceRef_140953E50(Service_140953B10* pService)
        : p(pService)
    {
        if (p)
            (++(*(std::atomic<int>*)(&p->nRefs)));
    }
    ~ServiceRef_140953E50()
    {
        if (p && ((*(std::atomic<int>*)(&p->nRefs))--) == 1)
        {
            p->Destruct(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                ((void (*)(void*, int))sub_00000001407E3030)(p, 0);
        }
    }
};

struct Key_140953E50
{
    char pad0x00[0x18];
    char aKey[8]; // 0x18
};

struct Owner_140953E50
{
    char pad0x00[0x18];
    Service_140953B10* pService; // 0x18
};

struct Owner_140953080;
bool sub_0000000140953080(Owner_140953080*);   // 0x0000000140953080

inline bool ApplyKey_140953E50(const ServiceRef_140953E50& tService, int* pIndex, Key_140953E50* pKey, void* pExtra)
{
    return sub_0000000140F059B0(tService.p, *sub_0000000140F058C0(tService.p, pIndex, pKey->aKey), 0x19, pExtra);
}

// 0x0000000140953E50
bool sub_0000000140953E50(Owner_140953E50* pOwner, Key_140953E50** ppKey, void* pExtra)
{
    int nIndex;
    return ((bool (*)(Owner_140953E50*, Key_140953E50**, void*))sub_0000000140953080)(pOwner, ppKey, pExtra) && pOwner->pService
               ? ApplyKey_140953E50(ServiceRef_140953E50(pOwner->pService), &nIndex, *ppKey, pExtra)
               : false;
}
