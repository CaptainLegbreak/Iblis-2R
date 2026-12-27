#include <new>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The default allocator, which is installed on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = (IAllocator*)&g_DefaultAllocator;
    }
    return g_pAllocator;
}

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10

struct Group_140E78350;
struct Indices_1407CCF60
{
    const int* pData;                       // 0x00
    int nCount;                             // 0x08
};
void sub_0000000140E78350(Group_140E78350* pGroup, const Indices_1407CCF60& tIndices);   // 0x0000000140E78350

// An effect instance, counted, with its place in the group that plays it.
struct Instance_140894290
{
    virtual ~Instance_140894290();
    long volatile nReferences;              // 0x08
    char a0C[0x38 - 0xC];
    int nIndex;                             // 0x38
    char a3C[0x54];
    Group_140E78350* pGroup;                // 0x90

    void Release()
    {
        if (_InterlockedExchangeAdd(&nReferences, -1) == 1)
        {
            this->~Instance_140894290();
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
struct InstanceRef_140894290
{
    Instance_140894290* p;

    ~InstanceRef_140894290()
    {
        if (p)
            p->Release();
    }
    Instance_140894290* Get() const { return p; }
};
struct Object_140953100;
void sub_0000000140E80C40(Object_140953100* pObject, int nFlags);   // 0x0000000140E80C40
void sub_0000000140E80870(Instance_140894290* pInstance);   // 0x0000000140E80870
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Resource_1408AAD30
{
    void Release();   // 0x00000001408AAD30
};
struct ResourceRef_140894290
{
    Resource_1408AAD30* p;

    ~ResourceRef_140894290()
    {
        if (p)
            p->Release();
    }
};

struct D2Interface14092C060Strc
{
    virtual void Virtual00();
    virtual int Virtual01(void* pArg, int nValue);
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Free(void* pMemory);
};
extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

struct Entry_1408E12D0
{
    char a00[0x20];
};
void sub_00000001408E12D0(Entry_1408E12D0* pBegin, Entry_1408E12D0* pEnd);   // 0x00000001408E12D0
struct Array_140894290
{
    Entry_1408E12D0* pData;                 // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    ~Array_140894290()
    {
        sub_00000001408E12D0(pData, pData + nSize);
        if (nCapacity >= 0)
        {
            g_0000000141E36910->Free(pData);
            pData = nullptr;
        }
    }
};

// A playing effect: its resource, the instance and what it still has to spawn.
struct Node_140894290
{
    void* p00;                              // 0x00
    ResourceRef_140894290 tResource;        // 0x08
    InstanceRef_140894290 tInstance;        // 0x10
    bool bPlaying;                          // 0x18
    void* pSource;                          // 0x20
    void* p28;                              // 0x28
    Array_140894290 tEntries;               // 0x30

    void Stop()
    {
        bPlaying = false;
        if (IsPlaying())
            sub_0000000140E80870(tInstance.Get());
    }
    bool IsPlaying() const
    {
        if (tInstance.Get())
            return tInstance.Get()->nIndex >= 0;
        return bPlaying;
    }
    ~Node_140894290() { Stop(); }
};

inline void Remove_140894290(Group_140E78350* pGroup, int nIndex)
{
    const Indices_1407CCF60 tIndices = { &nIndex, 1 };
    sub_0000000140E78350(pGroup, tIndices);
}

struct Component_1404DD2E0
{
    Node_140894290* pNode;                  // 0x00

    void Reset();   // 0x0000000140894290
};

// Stops the effect, takes it out of its group and lets it go.
// 0x0000000140894290
void Component_1404DD2E0::Reset()
{
    Instance_140894290* pInstance = pNode->tInstance.Get();
    if (pInstance)
    {
        sub_0000000140E80C40(reinterpret_cast<Object_140953100*>(pInstance), 0);
        if (pInstance->pGroup && pInstance->nIndex >= 0)
            Remove_140894290(pInstance->pGroup, pInstance->nIndex);
    }
    sub_00000001407EA880();
    if (Node_140894290* pOld = pNode)
    {
        pOld->~Node_140894290();
        GetAllocator()->Free(pOld);
    }
    pNode = nullptr;
}
