// Destructor body of an object holding four shared references (+0x148, +0x150, +0x158, +0x178) and a holder at
// +0x168: sets its vtable, drops the references last member first, then runs the base part (0x140FA2F70).

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the same (pointer, flags) pair as the free hook; the extra flags argument is ignored

class RefObject_140FB5690
{
public:
    virtual void Destroy(int nFlags);
    long volatile nRefCount;        // 0x08
};

struct RefPtr_140FB5690
{
    RefObject_140FB5690* pObject;

    ~RefPtr_140FB5690()
    {
        RefObject_140FB5690* pRef = pObject;
        if (pRef && _InterlockedExchangeAdd(&pRef->nRefCount, -1) == 1)
        {
            pRef->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pRef, 0);
            else
                sub_00000001407E3030(pRef, 0);
        }
    }
};

struct Holder_140FB5F50
{
    void* pObject;

    void Release();   // 0x0000000140FB5F50
};

struct Object_0000000140FA2F70;
void sub_0000000140FA2F70(Object_0000000140FA2F70* pThis);   // 0x0000000140FA2F70

extern void const* g_00000001417B8B10[];   // 0x00000001417B8B10

struct Object_140FB5690
{
    const void* const* pVtable;   // 0x00
    unsigned char pad0x8[0x140];
    RefPtr_140FB5690 tRef148;   // 0x148
    RefPtr_140FB5690 tRef150;   // 0x150
    RefPtr_140FB5690 tRef158;   // 0x158
    unsigned char pad0x160[0x8];
    Holder_140FB5F50 tHolder;   // 0x168
    unsigned char pad0x170[0x8];
    RefPtr_140FB5690 tRef178;   // 0x178
};

// 0x0000000140FB5690
void sub_0000000140FB5690(Object_140FB5690* pThis)
{
    pThis->pVtable = (const void* const*)g_00000001417B8B10;
    pThis->tRef178.~RefPtr_140FB5690();
    pThis->tHolder.Release();
    pThis->tRef158.~RefPtr_140FB5690();
    pThis->tRef150.~RefPtr_140FB5690();
    pThis->tRef148.~RefPtr_140FB5690();
    sub_0000000140FA2F70(reinterpret_cast<Object_0000000140FA2F70*>(pThis));
}
