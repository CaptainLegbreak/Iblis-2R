// iblis: std:c++17
#include <algorithm>

struct IPayload_14007FF80
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

// A callback slot (bit 0 set: heap pointer; clear: the object lives in the slot) and the key it was registered under.
struct Entry_14007FCD0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08
    void* pKey;                             // 0x28

    IPayload_14007FF80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_14007FF80*)(nValue & ~1ull) : (IPayload_14007FF80*)this;
    }

    void Reset()
    {
        struct Held { IPayload_14007FF80* p; } object = { Get() };
        if (object.p)
        {
            object.p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct EntryArray_14007FCD0
{
    Entry_14007FCD0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    __forceinline Entry_14007FCD0* End() { return pData + nCount; }
};

// Removes the entry registered under pKey: the last entry moves into its place and the array shrinks by one (the body of
// sub_000000014007FCD0).
__forceinline void Remove(EntryArray_14007FCD0* pArray, void* pKey)
{
    Entry_14007FCD0* pEntry = std::find_if(pArray->pData, pArray->End(), [&pKey](const Entry_14007FCD0& t) { return pKey == t.pKey; });
    if (pEntry == pArray->End())
        return;
    Entry_14007FCD0* pLast = pArray->End() - 1;
    if (pEntry != pLast)
    {
        pEntry->Reset();
        sub_000000014007FF80(&pEntry->nValue, &pLast->nValue);
        pEntry->pKey = pLast->pKey;
    }
    --pArray->nCount;
    pLast->Reset();
}
void sub_000000014007FCD0(EntryArray_14007FCD0* pArray, void* pKey);   // 0x000000014007FCD0

struct Resource_14089C0D0
{
    void Release();   // 0x000000014089C0D0
};
extern Resource_14089C0D0* g_0000000141D27668;   // 0x0000000141D27668

// The arrays of callbacks this object registers itself with.
struct World_1404BB670
{
    char pad000[8];
    EntryArray_14007FCD0 t008;              // 0x008
    char pad018[0x10];
    EntryArray_14007FCD0 t028;              // 0x028
    char pad038[0x10];
    EntryArray_14007FCD0 t048;              // 0x048
    char pad058[0x5A8 - 0x58];
    EntryArray_14007FCD0 t5A8;              // 0x5A8
};
struct Registry_140244490;
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490

struct Owner_1404BB670
{
    char pad000[0xF40];
    void* pF40;                             // 0xF40
    void* pF48;                             // 0xF48
    void* pF50;                             // 0xF50
    void* pF58;                             // 0xF58
};

// Lets go of the global job and removes the object's four callbacks.
// 0x00000001404BB670
void sub_00000001404BB670(Owner_1404BB670* pOwner)
{
    if (g_0000000141D27668)
        g_0000000141D27668->Release();
    g_0000000141D27668 = nullptr;
    if (pOwner->pF40)
    {
        World_1404BB670* pWorld = (World_1404BB670*)sub_0000000140244490();
        sub_000000014007FCD0(&pWorld->t008, pOwner->pF40);
    }
    if (pOwner->pF48)
    {
        World_1404BB670* pWorld = (World_1404BB670*)sub_0000000140244490();
        sub_000000014007FCD0(&pWorld->t028, pOwner->pF48);
    }
    if (pOwner->pF50)
    {
        World_1404BB670* pWorld = (World_1404BB670*)sub_0000000140244490();
        Remove(&pWorld->t048, pOwner->pF50);
    }
    if (pOwner->pF58)
    {
        World_1404BB670* pWorld = (World_1404BB670*)sub_0000000140244490();
        Remove(&pWorld->t5A8, pOwner->pF58);
    }
}
