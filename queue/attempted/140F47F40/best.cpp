// 0x0000000140F47F40: resets the axis and value to their defaults, drops the held reference and every shared entry
// of the inline entry list, empties the list, then refreshes.

#include <intrin.h>

struct RefCounted_140F47F40
{
    struct Vtbl
    {
        void (*Slot0)(RefCounted_140F47F40* pThis);
        void (*Destroy)(RefCounted_140F47F40* pThis);
    };
    Vtbl* pVtbl;                            // 0x00
    long nRefs;                             // 0x08
};

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Shared_140F47F40
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};

struct Vector_140F47F40
{
    float x;
    float y;
    float z;
    float w;
};

struct Value_140F47F40
{
    double fValue;
    bool bSet;
};

struct EntryList_140F47F40
{
    unsigned int nCount;                    // 0x00
    char aStorage[0x0F];                    // 0x04 (8-byte aligned pointer storage inside)

    Shared_140F47F40** GetData() { return (Shared_140F47F40**)(((unsigned long long)aStorage + 7) & ~7ULL); }
    void Clear()
    {
        unsigned int nOld = nCount;
        Shared_140F47F40** ppEnd = GetData() + nOld;
        for (long long i = -(int)nOld; i < 0; ++i)
        {
            Shared_140F47F40* pEntry = ppEnd[i];
            if (pEntry && _InterlockedExchangeAdd(&pEntry->nRefs, -1) == 1)
            {
                pEntry->Destroy(0);
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pEntry, 0);
                else
                    sub_00000001407E3030(pEntry, 0);
            }
        }
        nCount = 0;
    }
};

struct State_140F47F40
{
    char unk0x00[0x60];
    RefCounted_140F47F40* pHeld;            // 0x60
    Vector_140F47F40 tAxis;                 // 0x68
    Value_140F47F40 tValue;                 // 0x78
    EntryList_140F47F40 tEntries;           // 0x88
};

struct Object_140F0A5F0;
void sub_0000000140F0A5F0(Object_140F0A5F0* pThis);   // 0x0000000140F0A5F0

// 0x0000000140F47F40
void sub_0000000140F47F40(State_140F47F40* pThis)
{
    Vector_140F47F40 tAxis;
    tAxis.x = 0.0f;
    tAxis.y = 0.0f;
    tAxis.z = 1.0f;
    Value_140F47F40 tValue;
    tValue.fValue = 0.0;
    tValue.bSet = false;
    pThis->tAxis = tAxis;
    pThis->tValue = tValue;
    RefCounted_140F47F40* pHeld = pThis->pHeld;
    if (pHeld)
    {
        pThis->pHeld = nullptr;
        if (_InterlockedExchangeAdd(&pHeld->nRefs, -1) == 1)
            pHeld->pVtbl->Destroy(pHeld);
    }
    pThis->tEntries.Clear();
    sub_0000000140F0A5F0((Object_140F0A5F0*)pThis);
}
