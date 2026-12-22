#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_0000000140F5BEE0(void* pMember);   // 0x0000000140F5BEE0

inline void Free_140F051F0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Unk140950E60Quat
{
    float x, y, z, w;
};

struct Unk140950E60
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    Unk140950E60Quat tRotation;             // 0x2C

    Unk140950E60();                         // 0x0000000140950E60
};

struct ReadWriteLock_1407F3760
{
    long volatile nState;
};

struct CallbackList_140F05EB0
{
    void* pElements;                        // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    ReadWriteLock_1407F3760 tLock;          // 0x10
    unsigned int volatile nVersion;         // 0x14

    void Call(void* pArgument);             // 0x0000000140F05EB0
    template <class T> void Send(T&& tArgument) { Call(&tArgument); }
};

extern const int g_0000000141716FAC;   // 0x0000000141716FAC

struct Object_140953100
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    CallbackList_140F05EB0 tCallbacks;      // 0x10
    void* pAt28;                            // 0x28
    char aPad30[0x38 - 0x30];
    int nIndex;                             // 0x38
    char aPad3C[0x48 - 0x3C];
    Unk140950E60 tTransform;                // 0x48
    char aPad88[0x90 - 0x88];
    void* pTarget;                          // 0x90
    void* pBlock;                           // 0x98
    char aPadA0[0xB6 - 0xA0];
    bool bNotify;                           // 0xB6

    void Reset();
};

void sub_0000000140F04F70(Object_140953100* pObject, int nFlags);   // 0x0000000140F04F70

struct Ref_140953100
{
    Object_140953100* pObject;

    explicit Ref_140953100(Object_140953100* p) : pObject(p) { if (pObject) _InterlockedIncrement(&pObject->nRefs); }
    ~Ref_140953100()
    {
        Object_140953100* p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            p->Destroy(0);
            Free_140F051F0(p);
        }
    }
};

// Puts the object back to its starting state: drops the member at 0x28, resets the transform, frees the block,
// tells the callbacks once (holding a reference to itself) when a notice is pending, and clears the index.
// 0x0000000140F051F0
void Object_140953100::Reset()
{
    if (pAt28)
    {
        sub_0000000140F5BEE0(pAt28);
        pAt28 = nullptr;
    }
    tTransform = Unk140950E60();
    if (pBlock)
        Free_140F051F0(pBlock);
    pBlock = nullptr;
    if (bNotify)
    {
        {
            CallbackList_140F05EB0* pList = &tCallbacks;
            Ref_140953100 tRef(this);
            pList->Call(&tRef);
        }
        bNotify = false;
    }
    sub_0000000140F04F70(this, 0);
    nIndex = g_0000000141716FAC;
}
