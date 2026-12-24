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
struct Name_140FB57F0 : Shared_0000000140614050
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_140FB57F0(const Name_140FB57F0* p)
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
__forceinline bool HasText_140FB57F0(const Name_140FB57F0* p)
{
    const char* pText = Data_140FB57F0(p);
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

struct Ref_140FB57F0
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Ref_140FB57F0() : p(nullptr) {}
    __forceinline explicit Ref_140FB57F0(Shared_0000000140614050* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140FB57F0(const Ref_140FB57F0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140FB57F0(Ref_140FB57F0&& t) : p(nullptr) { *this = (Ref_140FB57F0&&)t; }
    __forceinline Ref_140FB57F0& operator=(Ref_140FB57F0&& t)
    {
        Shared_0000000140614050* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
        return *this;
    }
    __forceinline void Set(Shared_0000000140614050* pNew) { sub_000000014061D0E0(reinterpret_cast<SharedRef_0000000140614050*>(this), pNew); }
    __forceinline const Name_140FB57F0* Name() const { return static_cast<const Name_140FB57F0*>(p); }
    __forceinline ~Ref_140FB57F0()
    {
        if (p)
            p->Release();
    }
    void sub_00000001407E5090(const char* szPath, unsigned int nLength);   // 0x00000001407E5090
};
// A temporary that is only given up.
struct Temp_140FB57F0
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Temp_140FB57F0() : p(nullptr) {}
    __forceinline ~Temp_140FB57F0()
    {
        if (p && p->Drop())
            p->Delete();
    }
    __forceinline Ref_140FB57F0&& Move() { return reinterpret_cast<Ref_140FB57F0&&>(*this); }
};
struct Loader_140FB57F0
{
    virtual void v00(); virtual void v08(); virtual void v10(); virtual void v18(); virtual void v20(); virtual void v28();
    virtual Ref_140FB57F0 Load(const Ref_140FB57F0& tName, int nArg);   // 0x30
    virtual void v38(); virtual void v40(); virtual void v48();
    virtual bool Has(const Ref_140FB57F0& tName, int nArg);   // 0x50
};
struct Context_140FB57F0
{
    virtual void v00();
    virtual Loader_140FB57F0** Loaders();   // 0x08
};
struct Owner_140FB57F0
{
    char unk0x00[0x40];
    Context_140FB57F0* pContext;            // 0x040
    char unk0x48[0x144 - 0x48];
    int nKind;                              // 0x144
    Shared_0000000140614050* pText;         // 0x148
    Ref_140FB57F0 tName;                    // 0x150
    char unk0x158[0x178 - 0x158];
    Ref_140FB57F0 tLoaded;                  // 0x178

    __forceinline Loader_140FB57F0* Loader() const { return *pContext->Loaders(); }
};
void sub_00000001407E4EC0(Ref_140FB57F0* pText);   // 0x00000001407E4EC0
void sub_0000000140FB5D70(Owner_140FB57F0* pOwner);   // 0x0000000140FB5D70
void sub_00000001407EC940(Owner_140FB57F0* pOwner);   // 0x00000001407EC940

__forceinline void Clear_140FB57F0(Ref_140FB57F0& t) { t = Temp_140FB57F0().Move(); }

// Fetches the text again: from what the name leads to, or from the text itself with its escapes resolved.
// 0x0000000140FB57F0
bool sub_0000000140FB57F0(Owner_140FB57F0* pOwner)
{
    pOwner->tLoaded = Temp_140FB57F0().Move();
    if (pOwner->nKind == 1)
    {
        if (HasText_140FB57F0(pOwner->tName.Name()))
        {
            Loader_140FB57F0* pLoader = *pOwner->pContext->Loaders();
            if (pLoader->Has(pOwner->tName, 0))
                pOwner->tLoaded = pLoader->Load(pOwner->tName, 0);
        }
    }
    else
    {
        pOwner->tLoaded.Set(pOwner->pText);
        sub_00000001407E4EC0(&pOwner->tLoaded);
    }
    sub_0000000140FB5D70(pOwner);
    sub_00000001407EC940(pOwner);
    return true;
}
