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
struct Name_140F314C0 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_140F314C0(const Name_140F314C0* p)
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
__forceinline bool HasText_140F314C0(const Name_140F314C0* p)
{
    const char* pText = Data_140F314C0(p);
    int nHas = 0;
    if (pText && *pText)
        nHas = 1;
    return nHas != 0;
}

struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
// Assigns a new shared object: takes a reference to it and drops the old one, destroying and freeing it on the last.
// The verified callee, in the unit so that the compiler knows which registers it leaves alone, as the link did.
// 0x00000001405AD780
static __declspec(noinline) void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared)
{
    Shared_00000001405A5060* pOld = pRef->pShared;
    if (pShared == pOld)
    {
        return;
    }
    if (pShared)
    {
        pShared->AddRef();
        pOld = pRef->pShared;
    }
    pRef->pShared = pShared;
    if (pOld && pOld->Drop())
        pOld->Delete();
}

struct Ref_140F314C0
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Ref_140F314C0() : p(nullptr) {}
    __forceinline explicit Ref_140F314C0(Shared_00000001405A5060* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F314C0(const Ref_140F314C0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F314C0(Ref_140F314C0&& t) : p(nullptr) { *this = (Ref_140F314C0&&)t; }
    __forceinline Ref_140F314C0& operator=(Ref_140F314C0&& t)
    {
        Shared_00000001405A5060* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
        return *this;
    }
    __forceinline void Set(Shared_00000001405A5060* pNew) { sub_00000001405AD780(reinterpret_cast<SharedRef_00000001405A5060*>(this), pNew); }
    __forceinline const Name_140F314C0* Name() const { return static_cast<const Name_140F314C0*>(p); }
    __forceinline ~Ref_140F314C0()
    {
        if (p)
            p->Release();
    }
    void sub_0000000140773F70(const char* szPath, unsigned int nLength);   // 0x0000000140773F70
};
// A temporary that is only given up.
struct Temp_140F314C0
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Temp_140F314C0() : p(nullptr) {}
    __forceinline ~Temp_140F314C0()
    {
        if (p && p->Drop())
            p->Delete();
    }
    __forceinline Ref_140F314C0&& Move() { return reinterpret_cast<Ref_140F314C0&&>(*this); }
};
struct Loader_140F314C0
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual Ref_140F314C0 Load(const Ref_140F314C0& tName, int nArg);   // 0x30
    virtual void v38(); virtual void v40(); virtual void v48();
    virtual bool Has(const Ref_140F314C0& tName, int nArg);   // 0x50
};
struct Context_140F314C0
{
    virtual void v00();
    virtual Loader_140F314C0** Loaders();   // 0x08
};
struct Owner_140F314C0
{
    char unk0x00[0x40];
    Context_140F314C0* pContext;            // 0x040
    char unk0x48[0x144 - 0x48];
    int nKind;                              // 0x144
    Shared_00000001405A5060* pText;         // 0x148
    Ref_140F314C0 tName;                    // 0x150
    char unk0x158[0x178 - 0x158];
    Ref_140F314C0 tLoaded;                  // 0x178

    __forceinline Loader_140F314C0* Loader() const { return *pContext->Loaders(); }
};
void sub_0000000140773DA0(Ref_140F314C0* pText);   // 0x0000000140773DA0
// iblis: differs resolves the escapes of the text in place; the other unit names the same shared text differently
void sub_0000000140F31A40(Owner_140F314C0* pOwner);   // 0x0000000140F31A40
void sub_000000014077B820(Owner_140F314C0* pOwner);   // 0x000000014077B820
// iblis: differs called with the owner here; the other units forward their own argument registers

__forceinline void Clear_140F314C0(Ref_140F314C0& t) { t = Temp_140F314C0().Move(); }

// Fetches the text again: from what the name leads to, or from the text itself with its escapes resolved.
// 0x0000000140F314C0
bool sub_0000000140F314C0(Owner_140F314C0* pOwner)
{
    pOwner->tLoaded = Temp_140F314C0().Move();
    if (pOwner->nKind == 1)
    {
        if (HasText_140F314C0(pOwner->tName.Name()))
        {
            Loader_140F314C0* pLoader = *pOwner->pContext->Loaders();
            if (pLoader->Has(pOwner->tName, 0))
                pOwner->tLoaded = pLoader->Load(pOwner->tName, 0);
        }
    }
    else
    {
        pOwner->tLoaded.Set(pOwner->pText);
        sub_0000000140773DA0(&pOwner->tLoaded);
    }
    sub_0000000140F31A40(pOwner);
    sub_000000014077B820(pOwner);
    return true;
}
