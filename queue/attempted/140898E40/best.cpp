// iblis: std:c++17
// Looks the name's entity up in the group's table, starting at the place the last look-up stopped, then points the
// entity's resource component at the file and, while it isn't loaded, marks the entity as waiting for it.
struct Resource_140898E40
{
    char pad000[0xC8];
    unsigned char nState;                   // 0xC8, 4: loaded
};
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
void Release(void* pMember);   // 0x00000001408DF3D0

// A counted reference to a resource.
struct ResourceRef_140898E40
{
    Resource_140898E40* p;                  // 0x00
    ~ResourceRef_140898E40()
    {
        if (p)
            Release(p);
    }
    ResourceRef_140898E40& operator=(ResourceRef_140898E40&& t)
    {
        if (p)
            Release(p);
        p = t.p;
        t.p = nullptr;
        return *this;
    }
};
class Manager_1407D4400
{
public:
    ResourceRef_140898E40 Open(const char* szPath);   // 0x00000001407D4400
};
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Registry_140173C70;
struct Component_14080B930
{
    ResourceRef_140898E40 tResource;        // 0x00
};
Component_14080B930* sub_000000014080B930(Registry_140173C70* pRegistry, unsigned int nEntity);   // 0x000000014080B930
struct Delegate_140898E40
{
    void (*pFn)(void* pInstance, void* pRegistry, unsigned int nEntity);   // 0x00
    void* pInstance;                        // 0x08
};
struct Pool_140173C70
{
    char pad00[0x38];
    Delegate_140898E40* pBegin;             // 0x38
    Delegate_140898E40* pEnd;               // 0x40
};
Pool_140173C70& sub_000000014053DA00(Registry_140173C70* pRegistry);   // 0x000000014053DA00
void sub_00000001404CAC50(Pool_140173C70* pPool, int nEntity);   // 0x00000001404CAC50

struct Entry_140898E40
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_140898E40
{
    Entry_140898E40* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_140898E40* begin() const { return pData; }
    Entry_140898E40* end() const { return &pData[nSize]; }
};
struct Group_140898E40
{
    void* p00;                              // 0x00
    Registry_140173C70* pRegistry;          // 0x08
    Span_140898E40 tEntries;                // 0x10
};
struct World_140898E40
{
    void* p00;                              // 0x00
    Registry_140173C70* pRegistry;          // 0x08
};

// The captures of the function object.
struct Lambda_140898E40
{
    Group_140898E40& tGroup;                // 0x00
    Entry_140898E40*& pCursor;              // 0x08
    World_140898E40*& pWorld;               // 0x10

    void sub_0000000140898E40(const unsigned int& nKey, const char* const& szPath) const;
};

template <class I, class P> __forceinline I FindIf(I pFirst, I pLast, P tPred)
{
    for (; pFirst != pLast; ++pFirst)
        if (tPred(*pFirst))
            return pFirst;
    return pLast;
}
struct Pred_140898E40
{
    const unsigned int& nKey;
    bool operator()(const Entry_140898E40& t) const { return t.nKey == nKey; }
};
template <class P> inline Entry_140898E40* Find(Span_140898E40& t, Entry_140898E40*& pCursor, P tPred)
{
    Entry_140898E40* const pEnd = t.end();
    for (Entry_140898E40* p = pCursor; p != t.end(); ++p) if (tPred(*p)) return p; for (Entry_140898E40* p = t.begin(); p != pCursor; ++p) if (tPred(*p)) return p; return t.end();
}
inline void Emplace(Registry_140173C70* pRegistry, unsigned int nEntity)
{
    Pool_140173C70* pPool = &sub_000000014053DA00(pRegistry);
    sub_00000001404CAC50(pPool, nEntity);
    Delegate_140898E40* pEnd = pPool->pEnd;
    for (Delegate_140898E40* pDelegate = pPool->pBegin; pDelegate != pEnd; ++pDelegate)
        pDelegate->pFn(pDelegate->pInstance, pRegistry, nEntity);
}
inline unsigned char State(const Resource_140898E40* p)
{
    _ReadWriteBarrier();
    const unsigned char n = p->nState;
    _ReadWriteBarrier();
    return n;
}

// 0x0000000140898E40
void Lambda_140898E40::sub_0000000140898E40(const unsigned int& nKey, const char* const& szPath) const
{
    Group_140898E40& g = tGroup;
    Entry_140898E40* pFound = Find(g.tEntries, pCursor, Pred_140898E40{ nKey });
    if (pFound == tGroup.tEntries.end())
        return;
    pCursor = pFound;
    const unsigned int nEntity = pFound->nEntity;
    Component_14080B930* pComponent = sub_000000014080B930(tGroup.pRegistry, nEntity);
    World_140898E40*& pTarget = pWorld;
    pComponent->tResource = ((Manager_1407D4400*)((char*)sub_00000001407EA880() + 0xEDF8))->Open(szPath);
    if (pComponent->tResource.p && State(pComponent->tResource.p) != 4)
        Emplace(pTarget->pRegistry, nEntity);
}
