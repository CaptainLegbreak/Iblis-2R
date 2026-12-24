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
    long volatile nRefs;                     // 0x08
    int n0C;                                // 0x0C

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline bool Drop() { return (*(std::atomic<int>*)&nRefs)-- == 1; }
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
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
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
struct Name_140772180 : Shared_00000001405A5060
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_140772180(const Name_140772180* p)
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
__forceinline bool HasText_140772180(const Name_140772180* p)
{
    const char* pText = Data_140772180(p);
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

struct Ref_140772180
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline Ref_140772180() : p(nullptr) {}
    __forceinline explicit Ref_140772180(Shared_00000001405A5060* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140772180(const Ref_140772180& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140772180(Ref_140772180&& t) : p(nullptr) { *this = (Ref_140772180&&)t; }
    __forceinline Ref_140772180& operator=(Ref_140772180&& t)
    {
        Shared_00000001405A5060* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
        return *this;
    }
    __forceinline void Set(Shared_00000001405A5060* pNew) { sub_00000001405AD780(reinterpret_cast<SharedRef_00000001405A5060*>(this), pNew); }
    __forceinline const Name_140772180* Name() const { return static_cast<const Name_140772180*>(p); }
    __forceinline ~Ref_140772180()
    {
        if (p)
            p->Release();
    }
    void sub_0000000140773F70(const char* szPath, unsigned int nLength);   // 0x0000000140773F70
};
struct String_1407737E0;
String_1407737E0* sub_00000001407737E0(String_1407737E0* pText, const char* szText);   // 0x00000001407737E0

// A text made from characters.
struct Raw_140772180
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline ~Raw_140772180()
    {
        if (p)
            p->Release();
    }
};
__forceinline Ref_140772180 Make_140772180(const char* szText)
{
    Raw_140772180 tRaw;
    return Ref_140772180(reinterpret_cast<Ref_140772180&&>(*sub_00000001407737E0(reinterpret_cast<String_1407737E0*>(&tRaw), szText)));
}
struct Text_140772180
{
    Shared_00000001405A5060* p;             // 0x00

    // One path below another.
    __forceinline Text_140772180(const Ref_140772180& a, const Text_140772180& b) : p(a.p)
    {
        if (p)
            p->AddRef();
        const Name_140772180* pName = static_cast<const Name_140772180*>(b.p);
        if (HasText_140772180(pName))
        {
            unsigned int nLength = pName->nLength & 0x3FFFFFFF;
            const char* pText = pName->aText;
            if (pName->nLength < 0)
                pText = *(const char* const*)pText;
            reinterpret_cast<Ref_140772180*>(this)->sub_0000000140773F70(pText, nLength);
        }
    }
    __forceinline ~Text_140772180()
    {
        if (p && p->Drop())
            p->Delete();
    }
    Ref_140772180 sub_0000000140774D90(char cFrom, char cTo) const;   // 0x0000000140774D90
    Ref_140772180 sub_0000000140772180() const;
};

// The name of a package's index, with its blanks replaced.
// 0x0000000140772180
Ref_140772180 Text_140772180::sub_0000000140772180() const
{
    Text_140772180 tWhole(Make_140772180("_pksi_"), *this);
    return tWhole.sub_0000000140774D90(' ', '_');
}
