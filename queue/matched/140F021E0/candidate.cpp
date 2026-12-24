// iblis: std:c++17
#include <atomic>

// A class's description, with those of the classes it derives from.
struct Class_140F021E0
{
    void* p00;                              // 0x00
    const Class_140F021E0* pClass;          // 0x08
    void* p10;                              // 0x10
};
struct ClassInfo_140F021E0
{
    char aPad00[0x10];
    const Class_140F021E0* pBases;          // 0x10
    unsigned int nBases;                    // 0x18
};
extern long long g_0000000141D1FF98;   // 0x0000000141D1FF98

// A counted object. The original changes the count with lock inc [p+8] and lock xadd [p+8].
struct Object_140F021E0
{
    virtual void Unk00();
    virtual void Free();                    // 0x08
    virtual void Unk10();
    virtual void Unk18();
    virtual const ClassInfo_140F021E0* GetClass() const;   // 0x20
    std::atomic<int> nRefs;                 // 0x08

    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
            Free();
    }
    __forceinline bool Is(const Class_140F021E0* pClass) const
    {
        const ClassInfo_140F021E0* pInfo = GetClass();
        if (!pInfo)
            return false;
        const unsigned int nBases = pInfo->nBases;
        for (unsigned int i = 0;; ++i)
        {
            const Class_140F021E0* pBases = pInfo->pBases;
            if (i >= nBases)
                break;
            if (pBases[i].pClass == pClass)
                return true;
        }
        return false;
    }
};
struct Ref_140F021E0
{
    Object_140F021E0* p;                    // 0x00

    __forceinline Ref_140F021E0() : p(nullptr) {}
    __forceinline explicit Ref_140F021E0(Object_140F021E0* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F021E0(const Ref_140F021E0& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_140F021E0()
    {
        if (p)
            p->Release();
    }
};
struct File_140F021E0
{
    char aPad00[0x18];
    Ref_140F021E0* pObjects;                // 0x18
    unsigned int nObjects;                  // 0x20

    __forceinline Ref_140F021E0 FindObject(const Class_140F021E0* pClass) const
    {
        for (Ref_140F021E0* pObject = pObjects, *pEnd = pObjects + nObjects; pObject != pEnd; ++pObject)
        {
            if (pObject->p && (const Class_140F021E0*)pObject->p->GetClass() == pClass)
                return *pObject;
        }
        return Ref_140F021E0();
    }
    __forceinline static Ref_140F021E0 Cast(const Ref_140F021E0& t)
    {
        if (!t.p || !t.p->Is((const Class_140F021E0*)g_0000000141D1FF98))
            return Ref_140F021E0();
        return Ref_140F021E0(t.p);
    }
    Ref_140F021E0 sub_0000000140F021E0() const;
};

// Finds the first object of a class in a file.
// 0x0000000140F021E0
Ref_140F021E0 File_140F021E0::sub_0000000140F021E0() const
{
    return Cast(FindObject((const Class_140F021E0*)g_0000000141D1FF98));
}
