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
    long volatile nRefs;                     // 0x08
    int n0C;                                // 0x0C

    __forceinline void AddRef() { ++*(std::atomic<int>*)&nRefs; }
    __forceinline bool Drop() { return (*(std::atomic<int>*)&nRefs)-- == 1; }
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
        if ((*(std::atomic<int>*)&nRefs)-- == 1)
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
struct Name_1407E32A0 : Shared_0000000140614050
{
    int nLength;                            // 0x10: the length in 30 bits, and the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them
};
// The characters of a shared text, which are in place or elsewhere, or null for none.
__forceinline const char* Data_1407E32A0(const Name_1407E32A0* p)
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
__forceinline bool HasText_1407E32A0(const Name_1407E32A0* p)
{
    const char* pText = Data_1407E32A0(p);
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

struct Ref_1407E32A0
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline Ref_1407E32A0() : p(nullptr) {}
    __forceinline explicit Ref_1407E32A0(Shared_0000000140614050* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_1407E32A0(const Ref_1407E32A0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_1407E32A0(Ref_1407E32A0&& t) : p(nullptr) { *this = (Ref_1407E32A0&&)t; }
    __forceinline Ref_1407E32A0& operator=(Ref_1407E32A0&& t)
    {
        Shared_0000000140614050* pOld = p;
        p = t.p;
        t.p = pOld;
        t.Set(nullptr);
        return *this;
    }
    __forceinline void Set(Shared_0000000140614050* pNew) { sub_000000014061D0E0(reinterpret_cast<SharedRef_0000000140614050*>(this), pNew); }
    __forceinline const Name_1407E32A0* Name() const { return static_cast<const Name_1407E32A0*>(p); }
    __forceinline ~Ref_1407E32A0()
    {
        if (p)
            p->Release();
    }
    void sub_00000001407E5090(const char* szPath, unsigned int nLength);   // 0x00000001407E5090
};
struct String_1407E4900;
String_1407E4900* sub_00000001407E4900(String_1407E4900* pText, const char* szText);   // 0x00000001407E4900

// A text made from characters.
struct Raw_1407E32A0
{
    Shared_0000000140614050* p;             // 0x00

    __forceinline ~Raw_1407E32A0()
    {
        if (p)
            p->Release();
    }
};
__forceinline Ref_1407E32A0 Make_1407E32A0(const char* szText)
{
    Raw_1407E32A0 tRaw;
    return Ref_1407E32A0(reinterpret_cast<Ref_1407E32A0&&>(*sub_00000001407E4900(reinterpret_cast<String_1407E4900*>(&tRaw), szText)));
}
struct Text_1407E32A0
{
    Shared_0000000140614050* p;             // 0x00

    // One path below another.
    __forceinline Text_1407E32A0(const Ref_1407E32A0& a, const Text_1407E32A0& b) : p(a.p)
    {
        if (p)
            p->AddRef();
        const Name_1407E32A0* pName = static_cast<const Name_1407E32A0*>(b.p);
        if (HasText_1407E32A0(pName))
        {
            unsigned int nLength = pName->nLength & 0x3FFFFFFF;
            const char* pText = pName->aText;
            if (pName->nLength < 0)
                pText = *(const char* const*)pText;
            reinterpret_cast<Ref_1407E32A0*>(this)->sub_00000001407E5090(pText, nLength);
        }
    }
    __forceinline ~Text_1407E32A0()
    {
        if (p && p->Drop())
            p->Delete();
    }
    Ref_1407E32A0 sub_00000001407E5EB0(char cFrom, char cTo) const;   // 0x00000001407E5EB0
    Ref_1407E32A0 sub_00000001407E32A0() const;
};

// The name of a package's index, with its blanks replaced.
// 0x00000001407E32A0
Ref_1407E32A0 Text_1407E32A0::sub_00000001407E32A0() const
{
    Text_1407E32A0 tWhole(Make_1407E32A0("_pksi_"), *this);
    return tWhole.sub_00000001407E5EB0(' ', '_');
}
