// iblis: std:c++17
#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Something counted: the original changes the count with lock inc and lock xadd on [p+8].
struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                 // 0x08
    int n0C;                                // 0x0C

    __forceinline void AddRef() { ++nRefs; }
    __forceinline bool Drop() { return nRefs-- == 1; }
    __forceinline void Delete()
    {
        Destroy(0);
        if (g_0000000141CF8068)
            g_0000000141CF8068(this, 0);
        else
            sub_0000000140771F10(this, 0);
    }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
        {
            Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(this, 0);
            else
                sub_0000000140771F10(this, 0);
        }
    }
};
// The characters of a shared text, after their count and length.
struct Name_140F227C0 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_140F227C0(const Name_140F227C0* p)
{
    const char* pText = nullptr;
    if (p)
    {
        pText = p->aText;
        if (p->nLength < 0)
            pText = *(const char* const*)pText;
    }
    return pText;
}
// Tells whether a shared text has any characters.
__forceinline bool HasText_140F227C0(const Name_140F227C0* p)
{
    const char* pText = Data_140F227C0(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}

struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

struct Ref_140F227C0
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Ref_140F227C0() : p(nullptr) {}
    __forceinline explicit Ref_140F227C0(Shared_00000001405A5060* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F227C0(const Ref_140F227C0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F227C0(Ref_140F227C0&& t) : p(nullptr) { *this = (Ref_140F227C0&&)t; }
    __forceinline Ref_140F227C0& operator=(Ref_140F227C0&& t)
    {
        Shared_00000001405A5060* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
        return *this;
    }
    __forceinline void Set(Shared_00000001405A5060* pNew) { sub_00000001405AD780(reinterpret_cast<SharedRef_00000001405A5060*>(this), pNew); }
    __forceinline const Name_140F227C0* Name() const { return static_cast<const Name_140F227C0*>(p); }
    __forceinline ~Ref_140F227C0()
    {
        if (p)
            p->Release();
    }
    void sub_0000000140773F70(const char* szPath, unsigned int nLength);   // 0x0000000140773F70
};
typedef Ref_140F227C0 Ref_0000000140F17E50;
struct Handle_0000000140F23F80
{
    void* pOwner;                           // 0x00
    void* pRegistry;                        // 0x08
};
void sub_0000000140F23F80(Handle_0000000140F23F80* pThis);   // 0x0000000140F23F80
struct Value_140F23EF0;
Value_140F23EF0* sub_0000000140F23EF0(Value_140F23EF0* pThis, const Value_140F23EF0* pOther);   // 0x0000000140F23EF0

// Says nothing but its type.
struct Tag_140F227C0 { __forceinline Tag_140F227C0() = default; };

struct Handle_0000000140F240B0
{
    Ref_140F227C0 tObject;                  // 0x00
    void* pRegistry;                        // 0x08
    Handle_0000000140F240B0();
};
struct Registry_0000000140F17E50
{
    Handle_0000000140F240B0 sub_0000000140F240B0(const Ref_0000000140F17E50& tSource, Tag_140F227C0 tTag, void* pArg);   // 0x0000000140F240B0
    // iblis: differs the third argument is an empty tag: the original sets no register for it
};
struct Context_140F227C0
{
    virtual void v00();
    virtual Registry_0000000140F17E50* Registry();   // 0x08
};

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
struct Owner_140F22CD0;
struct Delegate_140F319A0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)(Owner_140F22CD0*);                // 0x08
};
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70
struct Event_1408D2B50;
struct Delegate_1408D2B50;
Event_1408D2B50* sub_00000001408D2B50(Event_1408D2B50* pThis, const Delegate_1408D2B50* pHandler);   // 0x00000001408D2B50
void sub_0000000140F22E40(Owner_140F22CD0* pOwner);   // 0x0000000140F22E40

struct Loaded_140F227C0
{
    char unk0x00[0x48];
    int tListeners[1];                      // 0x48
};
struct Options_140F227C0
{
    bool b0;                                // 0x00
    bool b1;                                // 0x01
};
struct Panel_140F227C0
{
    char unk0x000[0x40];
    Context_140F227C0* pContext;            // 0x040
    char unk0x048[0x1E8 - 0x48];
    Ref_140F227C0 tName;                    // 0x1E8
    char unk0x1F0[0x218 - 0x1F0];
    Handle_0000000140F23F80 tOwner;         // 0x218
};

// Loads what the panel's name stands for and listens to it. Tells whether there is anything.
// 0x0000000140F227C0
bool sub_0000000140F227C0(Panel_140F227C0* pPanel, bool bAgain)
{
    if (!pPanel->tOwner.pOwner || bAgain)
    {
        if (pPanel->tOwner.pOwner)
        {
            Loaded_140F227C0* pOwner = static_cast<Loaded_140F227C0*>(pPanel->tOwner.pOwner);
            Delegate_140F319A0 tDelegate;
            tDelegate.pfnCallback = sub_0000000140F22E40;
            tDelegate.pObject = sub_00000001402DCFB0(pPanel);
            sub_00000001408D2A70(pOwner->tListeners, &tDelegate);
        }
        if (HasText_140F227C0(pPanel->tName.Name()))
        {
            Registry_0000000140F17E50* pRegistry = pPanel->pContext->Registry();
            Options_140F227C0 tOptions = { false, true };
            sub_0000000140F23EF0(reinterpret_cast<Value_140F23EF0*>(&pPanel->tOwner),
                reinterpret_cast<const Value_140F23EF0*>(&(const Handle_0000000140F240B0&)pRegistry->sub_0000000140F240B0(pPanel->tName, Tag_140F227C0{}, &tOptions)));
            if (pPanel->tOwner.pOwner)
            {
                Loaded_140F227C0* pOwner = static_cast<Loaded_140F227C0*>(pPanel->tOwner.pOwner);
                Delegate_140F319A0 tDelegate;
                tDelegate.pfnCallback = sub_0000000140F22E40;
                tDelegate.pObject = sub_00000001402DCFB0(pPanel);
                sub_00000001408D2B50(reinterpret_cast<Event_1408D2B50*>(pOwner->tListeners), reinterpret_cast<const Delegate_1408D2B50*>(&tDelegate));
            }
        }
        else
            sub_0000000140F23F80(&pPanel->tOwner);
    }
    return pPanel->tOwner.pOwner != nullptr;
}
