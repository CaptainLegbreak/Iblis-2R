// iblis: std:c++17
#include <atomic>
#include <float.h>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
unsigned int sub_0000000141585EC0(unsigned int nNew, unsigned int nMask);   // 0x0000000141585EC0
// iblis: differs _controlfp: the new control word and the mask, returning the old word

// The characters of a shared text, after their count and length. The count is a std::atomic<int>: the original changes it
// with lock xadd [p+8].
struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    int n0C;                                // 0x0C
    int nLength;                            // 0x10: the top bit says that the characters are elsewhere
    char aPad14[0xC];
    char aText[8];                          // 0x20: the characters, or the address of them

    __forceinline const char* Data() const
    {
        const char* sz = aText;
        if (nLength >= 0)
            return sz;
        return *(const char* const*)sz;
    }
    __forceinline unsigned int Length() const { return nLength & 0x3FFFFFFF; }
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
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
__declspec(noalias) void sub_00000001407E5090(SharedRef_0000000140614050* pRef, const char* pText, unsigned int nLength);   // 0x00000001407E5090

// A shared text.
struct Text_140F035D0
{
    Shared_0000000140614050* pShared;       // 0x00

    __forceinline Text_140F035D0() : pShared(nullptr) {}
    __forceinline ~Text_140F035D0()
    {
        Shared_0000000140614050* pOld = pShared;
        if (pOld)
            pOld->Release();
    }
    __forceinline const char* Data() const { return pShared ? pShared->Data() : nullptr; }
    __forceinline unsigned int Length() const { return pShared ? pShared->Length() : 0; }
    __forceinline bool IsEmpty() const
    {
        const char* sz = Data();
        return !sz || !*sz;
    }
    __forceinline Text_140F035D0& operator+=(const Text_140F035D0& t)
    {
        if (!t.IsEmpty())
            sub_00000001407E5090((SharedRef_0000000140614050*)this, t.Data(), t.Length());
        return *this;
    }
};

Text_140F035D0 sub_00000001407E4DB0(const char* pFormat, ...);   // 0x00000001407E4DB0
// iblis: differs returns the text by value, which is the hidden pointer of the recorded definition

// A class's description, with those of the classes it derives from.
struct Class_140F035D0
{
    void* p00;                              // 0x00
    const Class_140F035D0* pClass;          // 0x08
    void* p10;                              // 0x10
};
struct Bases_140F035D0
{
    const Class_140F035D0* p;               // 0x00
    unsigned int n;                         // 0x08
    __forceinline const Class_140F035D0& operator[](unsigned int i) const { return p[i]; }
};
struct ClassInfo_140F035D0
{
    char aPad00[0x10];
    Bases_140F035D0 tBases;                 // 0x10
    __forceinline Bases_140F035D0 View() const { return tBases; }
};
extern long long g_0000000141E0E900;   // 0x0000000141E0E900

// A version of the library: its major, minor and patch numbers above the revision.
struct Version_140F035D0
{
    unsigned int n;                         // 0x00
    __forceinline Version_140F035D0 operator&(const Version_140F035D0& t) const { Version_140F035D0 tR; tR.n = n & t.n; return tR; }
    __forceinline bool operator!=(const Version_140F035D0& t) const { return n != t.n; }
};
extern Version_140F035D0 g_0000000141D0B4F0;   // 0x0000000141D0B4F0

// A counted object of an effect file. The original changes the count with lock inc [p+8] and lock xadd [p+8].
struct Object_140F035D0
{
    virtual void Unk00();
    virtual void Free();                    // 0x08
    virtual void Unk10();
    virtual void Unk18();
    virtual const ClassInfo_140F035D0* GetClass() const;   // 0x20
    std::atomic<int> nRefs;                 // 0x08

    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
            Free();
    }
    __forceinline static bool Find(const Bases_140F035D0& t, const Class_140F035D0* pClass) { for (unsigned int i = 0; i < t.n; ++i) if (t.p[i].pClass == pClass) return true; return false; }
    __forceinline static bool Find2(const Class_140F035D0* p, unsigned int n, const Class_140F035D0* pClass) { for (unsigned int i = 0; i < n; ++i) if (p[i].pClass == pClass) return true; return false; }
    __forceinline static bool Find3(const ClassInfo_140F035D0* q, const Class_140F035D0* pClass) { for (unsigned int i = 0; i < q->tBases.n; ++i) if (q->tBases.p[i].pClass == pClass) return true; return false; }
    __forceinline bool Is(const Class_140F035D0* pClass) const
    {
        const ClassInfo_140F035D0* pInfo = GetClass();
        if (!pInfo)
            return false;
        const unsigned int n = pInfo->tBases.n; for (unsigned int i = 0;; ++i) { const Class_140F035D0* p = pInfo->tBases.p; if (i >= n) break; if (p[i].pClass == pClass) return true; }
        return false;
    }
};
template<class T> struct Ref_140F035D0
{
    T* p;                                   // 0x00

    __forceinline Ref_140F035D0() : p(nullptr) {}
    __forceinline Ref_140F035D0(T* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F035D0(const Ref_140F035D0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F035D0(Ref_140F035D0&& t) : p(t.p) { t.p = nullptr; }
    __forceinline Ref_140F035D0& operator=(Ref_140F035D0&& t)
    {
        T* pOld = p;
        p = t.p;
        t.p = pOld;
        return *this;
    }
    __forceinline ~Ref_140F035D0()
    {
        if (p)
            p->Release();
    }
    __forceinline T* operator->() const { return p; }
};
// What an object loads with it.
struct Resource_140F035D0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Load();                    // 0x50
    char aPad08[0x124];
    bool bLoaded;                           // 0x12C
};
struct First_140F035D0 : Object_140F035D0
{
    char aPad10[0x48];
    Resource_140F035D0* pResource;          // 0x58
};
struct Second_140F035D0 : Object_140F035D0
{
    char aPad10[0x98];
    Resource_140F035D0* pResource;          // 0xA8
};
struct Parts_140F035D0
{
    char aPad00[0x90];
    Ref_140F035D0<Second_140F035D0>* pSecond;   // 0x90
    unsigned int nSecond;                   // 0x98
    char aPad9C[0x24];
    Ref_140F035D0<First_140F035D0>* pFirst; // 0xC0
    unsigned int nFirst;                    // 0xC8
};
struct Layer_140F035D0
{
    char aPad00[0x50];
    Parts_140F035D0* pParts;                // 0x50
};
struct Entry_140F035D0
{
    char aPad00[0x50];
    Text_140F035D0 tName;                   // 0x50
    char aPad58[0x28];
    Layer_140F035D0** ppLayers;             // 0x80
    unsigned int nLayers;                   // 0x88
};
struct Entries_140F035D0
{
    Entry_140F035D0** p;                    // 0x00
    unsigned int n;                         // 0x08
};
struct Effect_140F035D0 : Object_140F035D0
{
    char aPad10[0x48];
    Entry_140F035D0** ppEntries;            // 0x58
    unsigned int nEntries;                  // 0x60

};
struct File_140F035D0
{
    char aPad00[0x18];
    Ref_140F035D0<Object_140F035D0>* pObjects;   // 0x18
    unsigned int nObjects;                  // 0x20
    char aPad24[0x1C];
    bool b40;                               // 0x40
    int n44;                                // 0x44
    Version_140F035D0 tVersion;             // 0x48

    __forceinline Ref_140F035D0<Object_140F035D0> FindObject(const Class_140F035D0* pClass) const
    {
        for (Ref_140F035D0<Object_140F035D0>* pObject = pObjects, *pEnd = pObjects + nObjects; pObject != pEnd; ++pObject)
        {
            if (pObject->p && (const Class_140F035D0*)pObject->p->GetClass() == pClass)
                return *pObject;
        }
        return Ref_140F035D0<Object_140F035D0>();
    }
    __forceinline Ref_140F035D0<Effect_140F035D0> FindFirst() const
    {
        return Cast(FindObject((const Class_140F035D0*)g_0000000141E0E900));
    }
    __forceinline static Ref_140F035D0<Effect_140F035D0> Cast(const Ref_140F035D0<Object_140F035D0>& t)
    {
        if (!t.p || !t.p->Is((const Class_140F035D0*)g_0000000141E0E900))
            return Ref_140F035D0<Effect_140F035D0>();
        return Ref_140F035D0<Effect_140F035D0>((Effect_140F035D0*)t.p);
    }
};
struct Key_140F044E0
{
    void* p0;                               // 0x00
    int n8;                                 // 0x08
};
struct List_140F044E0;
char* sub_0000000140F044E0(List_140F044E0* pList, Key_140F044E0* pKey);   // 0x0000000140F044E0
void sub_0000000140F03AA0(Effect_140F035D0* pEffect, Key_140F044E0* pKey);   // 0x0000000140F03AA0

struct FileRef_140F035D0
{
    File_140F035D0* p;                      // 0x00
};
// The values that begin a file: which parts of its version may be any, and its target.
struct Format_140F02E80
{
    bool b0;                                // 0x00
    bool b1;                                // 0x01
    bool b2;                                // 0x02
    bool b3;                                // 0x03
    bool b4;                                // 0x04
    bool b5;                                // 0x05
    int n8;                                 // 0x08

    __forceinline bool AnyVersion() const { return b1 & b2 & b3; }
    __forceinline bool Fits(bool bBaked, int nMagic, Version_140F035D0 tVersion) const
    {
        const int bAny_ = b1 & b2 & b3;
        if (b0 & (bAny_ & (n8 == 0)))
            return true;
        if (n8 != 0 && (bool)(n8 == 2) != bBaked)
            return false;
        if (!b0 && nMagic != 'EKAB')
            return false;
        if (!bAny_)
        {
            Version_140F035D0 tMask;
            tMask.n = 0xFFFFFFFF;
            if (b3)
            {
                if (!b2)
                    tMask.n = 0xFFFC0000;
                else if (!b1)
                    tMask.n = 0xFF000000;
            }
            if ((g_0000000141D0B4F0 & tMask) != (tVersion & tMask))
                return false;
        }
        return true;
    }
};
// Masks the floating point exceptions.
struct FloatScope_140F035D0
{
    unsigned int nOld;                      // 0x00

    __forceinline FloatScope_140F035D0()
    {
        nOld = sub_0000000141585EC0(0, 0);
        sub_0000000141585EC0(0x8001F, 0x8001F);
    }
    __forceinline ~FloatScope_140F035D0()
    {
        _clearfp();
        sub_0000000141585EC0(nOld, 0x8001F);
    }
};

// Takes the effect out of a loaded file, and loads what its layers need.
// 0x0000000140F035D0
Ref_140F035D0<Effect_140F035D0> sub_0000000140F035D0(const FileRef_140F035D0& tFile, const Format_140F02E80& tFormat, Key_140F044E0& tName)
{
    Ref_140F035D0<Effect_140F035D0> tEffect;
    if (tFile.p)
    {
        if (!tFormat.Fits(tFile.p->b40, tFile.p->n44, tFile.p->tVersion))
            return Ref_140F035D0<Effect_140F035D0>();
        tEffect = tFile.p->FindFirst();
        if (tEffect.p)
        {
            Entry_140F035D0* pEntry = (Entry_140F035D0*)sub_0000000140F044E0((List_140F044E0*)tEffect.p, &tName);
            if (!pEntry && tEffect->nEntries != 0)
            {
                if (tName.n8 == 0)
                    pEntry = tEffect->ppEntries[0];
                else
                {
                    Text_140F035D0 tNames;
                    const Entries_140F035D0& tList = *(const Entries_140F035D0*)&tEffect->ppEntries;
                    for (Entry_140F035D0** pp = tList.p, **ppEnd = tList.p + tList.n; pp != ppEnd; ++pp)
                        tNames += sub_00000001407E4DB0("%s\"%s\"", tNames.IsEmpty() ? "" : ", ", (*pp)->tName.Data());
                    return Ref_140F035D0<Effect_140F035D0>();
                }
            }
            {
                FloatScope_140F035D0 tScope;
                if (pEntry)
                {
                    for (unsigned int i = 0; i < pEntry->nLayers; ++i)
                    {
                        Layer_140F035D0* pLayer = pEntry->ppLayers[i];
                        if (pLayer)
                        {
                            for (unsigned int j = 0; j < pLayer->pParts->nFirst; ++j)
                            {
                                Ref_140F035D0<First_140F035D0> tFirst = pLayer->pParts->pFirst[j];
                                if (tFirst.p && tFirst->pResource && !tFirst->pResource->bLoaded)
                                    tFirst->pResource->Load();
                            }
                            for (unsigned int j = 0; j < pLayer->pParts->nSecond; ++j)
                            {
                                Ref_140F035D0<Second_140F035D0> tSecond = pLayer->pParts->pSecond[j];
                                if (tSecond.p && tSecond->pResource && !tSecond->pResource->bLoaded)
                                    tSecond->pResource->Load();
                            }
                        }
                    }
                }
            }
            if (tFormat.b5)
                sub_0000000140F03AA0(tEffect.p, &tName);
        }
    }
    return tEffect;
}
