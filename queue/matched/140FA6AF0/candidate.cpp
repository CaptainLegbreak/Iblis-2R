// iblis: std:c++17
#include <atomic>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

// Something counted: the original changes the count with lock inc and lock xadd on [p+8].
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;                 // 0x08
    int n0C;                                // 0x0C

    __forceinline void AddRef() { ++nRefs; }
    __forceinline bool Drop() { return nRefs-- == 1; }
    __forceinline void Delete()
    {
        Destroy(0);
        if (g_0000000141DE7278)
            g_0000000141DE7278(this, 0);
        else
            sub_00000001407E3030(this, 0);
    }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
        {
            Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(this, 0);
            else
                sub_00000001407E3030(this, 0);
        }
    }
};
// The characters of a shared text, after their count and length.
struct Name_140FA6AF0 : Shared_0000000140614050
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_140FA6AF0(const Name_140FA6AF0* p)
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
__forceinline bool HasText_140FA6AF0(const Name_140FA6AF0* p)
{
    const char* pText = Data_140FA6AF0(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}

struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Ref_140FA6AF0
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Ref_140FA6AF0() : p(nullptr) {}
    __forceinline explicit Ref_140FA6AF0(Shared_0000000140614050* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140FA6AF0(const Ref_140FA6AF0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140FA6AF0(Ref_140FA6AF0&& t) : p(nullptr) { *this = (Ref_140FA6AF0&&)t; }
    __forceinline Ref_140FA6AF0& operator=(Ref_140FA6AF0&& t)
    {
        Shared_0000000140614050* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
        return *this;
    }
    __forceinline void Set(Shared_0000000140614050* pNew) { sub_000000014061D0E0(reinterpret_cast<SharedRef_0000000140614050*>(this), pNew); }
    __forceinline const Name_140FA6AF0* Name() const { return static_cast<const Name_140FA6AF0*>(p); }
    __forceinline ~Ref_140FA6AF0()
    {
        if (p)
            p->Release();
    }
    void sub_00000001407E5090(const char* szPath, unsigned int nLength);   // 0x00000001407E5090
};
typedef Ref_140FA6AF0 Ref_0000000140F9C180;
struct Handle_0000000140FA82B0
{
    void* pOwner;                           // 0x00
    void* pRegistry;                        // 0x08
};
void sub_0000000140FA82B0(Handle_0000000140FA82B0* pThis);   // 0x0000000140FA82B0
struct Value_140FA8220;
Value_140FA8220* sub_0000000140FA8220(Value_140FA8220* pThis, const Value_140FA8220* pOther);   // 0x0000000140FA8220

// Says nothing but its type.
struct Tag_140FA6AF0 { __forceinline Tag_140FA6AF0() = default; };

struct Handle_0000000140FA83E0
{
    Ref_140FA6AF0 tObject;                  // 0x00
    void* pRegistry;                        // 0x08
    Handle_0000000140FA83E0();
};
struct Registry_0000000140F9C180
{
    Handle_0000000140FA83E0 sub_0000000140FA83E0(const Ref_0000000140F9C180& tSource, Tag_140FA6AF0 tTag, void* pArg);   // 0x0000000140FA83E0
    // iblis: differs the third argument is an empty tag: the original sets no register for it
};
struct Context_140FA6AF0
{
    virtual void v00();
    virtual Registry_0000000140F9C180* Registry();   // 0x08
};

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
struct Owner_140FA7000;
struct Delegate_140FB5CD0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)(Owner_140FA7000*);                // 0x08
};
void sub_00000001409443A0(void* pListeners, Delegate_140FB5CD0* pDelegate);   // 0x00000001409443A0
struct Event_140944480;
struct Delegate_140944480;
Event_140944480* sub_0000000140944480(Event_140944480* pThis, const Delegate_140944480* pHandler);   // 0x0000000140944480
void sub_0000000140FA7170(Owner_140FA7000* pOwner);   // 0x0000000140FA7170

struct Loaded_140FA6AF0
{
    char unk0x00[0x48];
    int tListeners[1];                      // 0x48
};
struct Options_140FA6AF0
{
    bool b0;                                // 0x00
    bool b1;                                // 0x01
};
struct Panel_140FA6AF0
{
    char unk0x000[0x40];
    Context_140FA6AF0* pContext;            // 0x040
    char unk0x048[0x1E8 - 0x48];
    Ref_140FA6AF0 tName;                    // 0x1E8
    char unk0x1F0[0x218 - 0x1F0];
    Handle_0000000140FA82B0 tOwner;         // 0x218
};

// Loads what the panel's name stands for and listens to it. Tells whether there is anything.
// 0x0000000140FA6AF0
bool sub_0000000140FA6AF0(Panel_140FA6AF0* pPanel, bool bAgain)
{
    if (!pPanel->tOwner.pOwner || bAgain)
    {
        if (pPanel->tOwner.pOwner)
        {
            Loaded_140FA6AF0* pOwner = static_cast<Loaded_140FA6AF0*>(pPanel->tOwner.pOwner);
            Delegate_140FB5CD0 tDelegate;
            tDelegate.pfnCallback = sub_0000000140FA7170;
            tDelegate.pObject = sub_00000001403264A0(pPanel);
            sub_00000001409443A0(pOwner->tListeners, &tDelegate);
        }
        if (HasText_140FA6AF0(pPanel->tName.Name()))
        {
            Registry_0000000140F9C180* pRegistry = pPanel->pContext->Registry();
            Options_140FA6AF0 tOptions = { false, true };
            sub_0000000140FA8220(reinterpret_cast<Value_140FA8220*>(&pPanel->tOwner),
                reinterpret_cast<const Value_140FA8220*>(&(const Handle_0000000140FA83E0&)pRegistry->sub_0000000140FA83E0(pPanel->tName, Tag_140FA6AF0{}, &tOptions)));
            if (pPanel->tOwner.pOwner)
            {
                Loaded_140FA6AF0* pOwner = static_cast<Loaded_140FA6AF0*>(pPanel->tOwner.pOwner);
                Delegate_140FB5CD0 tDelegate;
                tDelegate.pfnCallback = sub_0000000140FA7170;
                tDelegate.pObject = sub_00000001403264A0(pPanel);
                sub_0000000140944480(reinterpret_cast<Event_140944480*>(pOwner->tListeners), reinterpret_cast<const Delegate_140944480*>(&tDelegate));
            }
        }
        else
            sub_0000000140FA82B0(&pPanel->tOwner);
    }
    return pPanel->tOwner.pOwner != nullptr;
}
