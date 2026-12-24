extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called through the same two-argument free hook signature as g_141CF8068

struct Shared_140779710
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Slot_140779710
{
    char unk0x00[8];
    Shared_140779710* pShared;              // 0x08
};

inline void Release_140779710(Shared_140779710* pShared)
{
    if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
    {
        pShared->Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(pShared, 0);
        else
            sub_0000000140771F10(pShared, 0);
    }
}

void sub_0000000140779710(Slot_140779710* pSlots, void* pUnused, int nCount);   // 0x0000000140779710

struct Shared_00000001405A5060;
void sub_00000001405A5060(Shared_00000001405A5060** ppShared);   // 0x00000001405A5060

// A shared reference released by 0x1405A5060.
struct Ref_140778D70
{
    Shared_00000001405A5060* pShared;
    ~Ref_140778D70() { sub_00000001405A5060(&pShared); }
};

struct SharedRef_140778D70
{
    Shared_140779710* pShared;
    ~SharedRef_140778D70() { Release_140779710(pShared); }
};

// An array of slots owned through the free hook.
struct SlotArray_140778D70
{
    Slot_140779710* pData;
    int nCount;

    ~SlotArray_140778D70()
    {
        if (pData)
        {
            sub_0000000140779710(pData, nullptr, nCount);
            if (pData)
            {
                if (g_0000000141CF8068)
                    g_0000000141CF8068(pData, 0);
                else
                    sub_0000000140771F10(pData, 0);
                pData = nullptr;
            }
        }
    }
};

struct Object_140778D70
{
    char unk0x00[0x68];
    Ref_140778D70 aRefs[2];                 // 0x68
    SharedRef_140778D70 tShared;            // 0x78
    SlotArray_140778D70 tSlots;             // 0x80

    ~Object_140778D70();
};

// Destructor: frees the slot array, then releases the shared object and the two references.
// 0x0000000140778D70
Object_140778D70::~Object_140778D70()
{
}
