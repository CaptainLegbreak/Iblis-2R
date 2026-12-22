extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nValue);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

struct Shared_140953080
{
    virtual void Destroy(int nFlags);
    long volatile nRefCount;                         // +0x08
    char aUnk0C[0x2C];
    unsigned int nFlags;                             // +0x38
};

struct Owner_140953080
{
    char aUnk00[0x18];
    Shared_140953080* pShared;                       // +0x18
    char aUnk20[0x10];
    bool bFlag;                                      // +0x30
};

void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
typedef void (*FreeFn_140953080)(void* pMemory, int nFlags);
extern FreeFn_140953080 g_0000000141DE7278;   // 0x0000000141DE7278

bool sub_0000000140953080(Owner_140953080* pOwner);   // 0x0000000140953080

struct Item_140953E50
{
    char aUnk00[0x18];
    char tName[1];                                   // +0x18
};

int* sub_0000000140F058C0(Shared_140953080* pShared, int* pDefault, const void* pName);   // 0x0000000140F058C0
bool sub_0000000140F059B0(Shared_140953080* pShared, int nKey, int nKind, void* pArg);   // 0x0000000140F059B0

// Holds a reference on the shared block for as long as it lives.
struct SharedRef_140953E50
{
    Shared_140953080* p;
    SharedRef_140953E50(Shared_140953080* pShared) : p(pShared)
    {
        if (p)
            _InterlockedIncrement(&p->nRefCount);
    }
    bool Ask(Item_140953E50* const& pItem, void* pArg)
    {
        int nDefault = 0;
        int* pDefault = &nDefault;
        return sub_0000000140F059B0(p, *sub_0000000140F058C0(p, pDefault, pItem->tName), 25, pArg);
    }
    ~SharedRef_140953E50()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
};

// Asks the owner's shared block about the item's name with kind 25, when the owner allows it.
// 0x0000000140953E50
bool sub_0000000140953E50(Owner_140953080* pOwner, Item_140953E50* const& pItem, void* pArg)
{
    return sub_0000000140953080(pOwner) && pOwner->pShared
        ? SharedRef_140953E50(pOwner->pShared).Ask(pItem, pArg)
        : false;
}
