// 0x0000000140EC3C10: resets the axis and value to their defaults, drops the held reference and every shared entry
// of the inline entry list, empties the list, then refreshes.
#include <atomic>
#include <intrin.h>

#include <intrin.h>

struct RefCounted_140EC3C10
{
    struct Vtbl
    {
        void (*Slot0)(RefCounted_140EC3C10* pThis);
        void (*Destroy)(RefCounted_140EC3C10* pThis);
    };
    Vtbl* pVtbl; // 0x00
    long nRefs;  // 0x08
};

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140EC3C10
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct Vector_140EC3C10
{
    float x;
    float y;
    float z;
    float w;
};

struct Value_140EC3C10
{
    double fValue;
    bool bSet;
};

struct EntryList_140EC3C10
{
    unsigned int nCount; // 0x00
    char aStorage[0x0F]; // 0x04 (8-byte aligned pointer storage inside)

    Shared_140EC3C10** GetData()
    {
        return (Shared_140EC3C10**)(((unsigned long long)aStorage + 7) & ~7ULL);
    }
    void Clear()
    {
        unsigned int nOld = nCount;
        Shared_140EC3C10** ppEnd = GetData() + nOld;
        for (long long i = -(int)nOld; i < 0; ++i)
        {
            Shared_140EC3C10* pEntry = ppEnd[i];
            if (pEntry && ((*(std::atomic<int>*)(&pEntry->nRefs))--) == 1)
            {
                pEntry->Destroy(0);
                if (g_0000000141CF8068)
                    g_0000000141CF8068(pEntry, 0);
                else
                    sub_0000000140771F10(pEntry, 0);
            }
        }
        nCount = 0;
    }
};

struct State_140EC3C10
{
    char unk0x00[0x60];
    RefCounted_140EC3C10* pHeld;  // 0x60
    Vector_140EC3C10 tAxis;       // 0x68
    Value_140EC3C10 tValue;       // 0x78
    EntryList_140EC3C10 tEntries; // 0x88
};

struct Object_140E862C0;
void sub_0000000140E862C0(Object_140E862C0* pThis); // 0x0000000140E862C0

// 0x0000000140EC3C10
void sub_0000000140EC3C10(State_140EC3C10* pThis)
{
    Vector_140EC3C10 tAxis;
    tAxis.x = 0.0f;
    tAxis.y = 0.0f;
    tAxis.z = 1.0f;
    Value_140EC3C10 tValue;
    tValue.fValue = 0.0;
    tValue.bSet = false;
    pThis->tAxis = tAxis;
    pThis->tValue = tValue;
    RefCounted_140EC3C10* pHeld = pThis->pHeld;
    if (pHeld)
    {
        pThis->pHeld = nullptr;
        if (((*(std::atomic<int>*)(&pHeld->nRefs))--) == 1)
            pHeld->pVtbl->Destroy(pHeld);
    }
    pThis->tEntries.Clear();
    sub_0000000140E862C0((Object_140E862C0*)pThis);
}
