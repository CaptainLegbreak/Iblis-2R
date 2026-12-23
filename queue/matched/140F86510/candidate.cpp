// iblis: std:c++17
#include <atomic>

// A class's description, with those of the classes it derives from.
struct Class_140F86510
{
    void* p00;                              // 0x00
    const Class_140F86510* pClass;          // 0x08
    void* p10;                              // 0x10
};
struct ClassInfo_140F86510
{
    char aPad00[0x10];
    const Class_140F86510* pBases;          // 0x10
    unsigned int nBases;                    // 0x18
};
extern long long g_0000000141E0F1C8;   // 0x0000000141E0F1C8

// A counted object. The original changes the count with lock inc [p+8] and lock xadd [p+8].
struct Object_140F86510
{
    virtual void Unk00();
    virtual void Free();                    // 0x08
    virtual void Unk10();
    virtual void Unk18();
    virtual const ClassInfo_140F86510* GetClass() const;   // 0x20
    std::atomic<int> nRefs;                 // 0x08

    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
            Free();
    }
    __forceinline bool Is(const Class_140F86510* pClass) const
    {
        const ClassInfo_140F86510* pInfo = GetClass();
        if (!pInfo)
            return false;
        const unsigned int nBases = pInfo->nBases;
        for (unsigned int i = 0;; ++i)
        {
            const Class_140F86510* pBases = pInfo->pBases;
            if (i >= nBases)
                break;
            if (pBases[i].pClass == pClass)
                return true;
        }
        return false;
    }
};
struct Ref_140F86510
{
    Object_140F86510* p;                    // 0x00

    __forceinline Ref_140F86510() : p(nullptr) {}
    __forceinline explicit Ref_140F86510(Object_140F86510* pNew) : p(pNew)
    {
        if (p)
            p->AddRef();
    }
    __forceinline Ref_140F86510(const Ref_140F86510& t) : p(t.p)
    {
        if (p)
            p->AddRef();
    }
    __forceinline ~Ref_140F86510()
    {
        if (p)
            p->Release();
    }
};
struct File_140F86510
{
    char aPad00[0x18];
    Ref_140F86510* pObjects;                // 0x18
    unsigned int nObjects;                  // 0x20

    __forceinline Ref_140F86510 FindObject(const Class_140F86510* pClass) const
    {
        for (Ref_140F86510* pObject = pObjects, *pEnd = pObjects + nObjects; pObject != pEnd; ++pObject)
        {
            if (pObject->p && (const Class_140F86510*)pObject->p->GetClass() == pClass)
                return *pObject;
        }
        return Ref_140F86510();
    }
    __forceinline static Ref_140F86510 Cast(const Ref_140F86510& t)
    {
        if (!t.p || !t.p->Is((const Class_140F86510*)g_0000000141E0F1C8))
            return Ref_140F86510();
        return Ref_140F86510(t.p);
    }
    Ref_140F86510 sub_0000000140F86510() const;
};

// Finds the first object of a class in a file.
// 0x0000000140F86510
Ref_140F86510 File_140F86510::sub_0000000140F86510() const
{
    return Cast(FindObject((const Class_140F86510*)g_0000000141E0F1C8));
}
