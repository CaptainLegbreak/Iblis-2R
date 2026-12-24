// Destructor body of an object holding four shared references (+0x148, +0x150, +0x158, +0x178) and a holder at
// +0x168: sets its vtable, drops the references last member first, then runs the base part (0x140F1EC40).

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_140F31360
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

struct RefPtr_140F31360
{
    RefObject_140F31360* pObject;

    ~RefPtr_140F31360()
    {
        RefObject_140F31360* pRef = pObject;
        if (pRef && _InterlockedExchangeAdd(&pRef->nRefCount, -1) == 1)
        {
            pRef->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pRef, 0);
            else
                sub_0000000140771F10(pRef, 0);
        }
    }
};

struct Holder_140F31C20
{
    void* pObject;

    void Release();   // 0x0000000140F31C20
};

struct Object_0000000140F1EC40;
void sub_0000000140F1EC40(Object_0000000140F1EC40* pThis);   // 0x0000000140F1EC40

extern void const* g_00000001416CB798[];   // 0x00000001416CB798

struct Object_140F31360
{
    const void* const* pVtable;   // 0x00
    unsigned char pad0x8[0x140];
    RefPtr_140F31360 tRef148;   // 0x148
    RefPtr_140F31360 tRef150;   // 0x150
    RefPtr_140F31360 tRef158;   // 0x158
    unsigned char pad0x160[0x8];
    Holder_140F31C20 tHolder;   // 0x168
    unsigned char pad0x170[0x8];
    RefPtr_140F31360 tRef178;   // 0x178
};

// 0x0000000140F31360
void sub_0000000140F31360(Object_140F31360* pThis)
{
    pThis->pVtable = (const void* const*)g_00000001416CB798;
    pThis->tRef178.~RefPtr_140F31360();
    pThis->tHolder.Release();
    pThis->tRef158.~RefPtr_140F31360();
    pThis->tRef150.~RefPtr_140F31360();
    pThis->tRef148.~RefPtr_140F31360();
    sub_0000000140F1EC40(reinterpret_cast<Object_0000000140F1EC40*>(pThis));
}
