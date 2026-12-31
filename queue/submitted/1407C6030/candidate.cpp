// iblis: std:c++17
// Finds the entity a key belongs to (searching on from the last hit), gives it a model component and has its model loaded.
#include <intrin.h>
#include <cstdint>
#include <cstring>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
// A string with room for 0x9A characters of its own; the capacity's top bit is set while the text is there.
struct String_1407C6030
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aBuffer[0xA0];             // 0x18

    __forceinline String_1407C6030()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000009Aull;
    }
    __forceinline ~String_1407C6030()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    __forceinline String_1407C6030& operator=(const String_1407C6030& t)
    {
        if (this != &t)
            ((String_1400357E0*)this)->assign(t.pData, t.nSize);
        return *this;
    }
};
struct Resource_1408DD330
{
    char pad00[0xC8];
    volatile unsigned char nState;   // 0xC8, 4: loaded (the locked write to it is at 0x1408DCFA5, in the function that 0x1407C3620 loads with)

    void Release();   // 0x00000001408DD330
};
struct ResourceRef_1407C3620
{
    Resource_1408DD330* p;          // 0x00

    __forceinline ResourceRef_1407C3620() : p(nullptr) {}
    __forceinline ~ResourceRef_1407C3620()
    {
        if (p)
            p->Release();
    }
    __forceinline ResourceRef_1407C3620& operator=(ResourceRef_1407C3620&& t)
    {
        if (p)
            p->Release();
        p = t.p;
        t.p = nullptr;
        return *this;
    }
};
struct Loader_1407C3620
{
    ResourceRef_1407C3620 Load(const char* szPath, int nFlags);   // 0x00000001407C3620
};
// A list of numbers.
struct Array_14009C760
{
    unsigned int* pData;                        // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void PushBack(const unsigned int& n)
    {
        const unsigned long long nIndex = &n - pData;
        if (nSize == nCapacity)
            sub_000000014009C760(this, nCapacity + 1);
        unsigned int* const pTo = &pData[nSize];
        if (nIndex < nSize)
            *pTo = pData[nIndex];
        else
            *pTo = n;
        ++nSize;
    }
    static void sub_000000014009C760(Array_14009C760* pThis, unsigned long long nRequired);   // 0x000000014009C760
};
struct Object_1407C6030
{
    String_1407C6030 tName;                          // 0x00
    float fB8 = 3.5f;                                // 0xB8
    bool bBC = false;                                // 0xBC
    ResourceRef_1407C3620 tC0;                       // 0xC0

    __forceinline Object_1407C6030() {}
};
struct Source_1407C6030
{
    String_1407C6030 tName;                          // 0x00
    float fB8;                                       // 0xB8
    bool bBC;                                        // 0xBC
};
// The entities whose model is ready at once.
struct Ready_1407C6030
{
    Array_14009C760* pList;                          // 0x00

    __forceinline void operator()(unsigned int nEntity, const Source_1407C6030& tFrom, Object_1407C6030& tTo) const
    {
        tTo.tName = tFrom.tName;
        tTo.fB8 = tFrom.fB8;
        tTo.bBC = tFrom.bBC;
        tTo.tC0 = reinterpret_cast<Loader_1407C3620*>((char*)sub_00000001407EA880() + 0x160A8)->Load(tFrom.tName.pData, 1);
        if (tTo.tC0.p->nState == 4)
            pList->PushBack(nEntity);
    }
};
typedef Object_1407C6030 Element_1407C6030;
// The pool's components.
struct Vector_1407C6030
{
    void* p[3];

    void PushBack(Element_1407C6030&& t);   // 0x00000001407C9090
    Element_1407C6030& operator[](unsigned long long n) { return static_cast<Element_1407C6030*>(p[0])[n]; }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Pool_140539110 : entt::basic_sparse_set<entt::entity>
{
    Vector_1407C6030 tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    __forceinline Element_1407C6030& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tInstances.PushBack(Element_1407C6030{});
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};
struct Registry_140539110
{
    Pool_140539110& Assure();   // 0x0000000140539110
};
struct Entry_1407C6030
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_1407C6030
{
    Entry_1407C6030* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1407C6030* begin() const { return pData; }
    Entry_1407C6030* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_1407C6030
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_1407C6030* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1407C6030* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1407C6030* Circular(Entry_1407C6030* pBegin, Entry_1407C6030* pEnd, Entry_1407C6030* pHint, unsigned int nKey, const Table_1407C6030* pTable)
{
    Entry_1407C6030* p = pHint;
    do
    {
        if (p == pEnd)
        {
            p = pBegin;
            while (p != pHint)
            {
                if (p->nKey == nKey)
                    return p;
                ++p;
            }
            return pTable->End();
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

struct Visitor_1407C6030
{
    Table_1407C6030* pTable;                // 0x00
    Entry_1407C6030** ppHint;               // 0x08
    const Ready_1407C6030* pReady;          // 0x10

    void sub_00000001407C6030(unsigned int nKey, const Source_1407C6030& tFrom) const;   // 0x00000001407C6030
};

// 0x00000001407C6030
void Visitor_1407C6030::sub_00000001407C6030(unsigned int nKey, const Source_1407C6030& tFrom) const
{
    Table_1407C6030* const p = pTable;
    const Span_1407C6030& t = reinterpret_cast<const Span_1407C6030&>(p->pEntries);
    Entry_1407C6030* const pHint = *ppHint;
    Entry_1407C6030* pStart = t.begin();
    Entry_1407C6030*& rStart = pStart;   // non-original: read through a reference, which gives the table and the first entry their registers
    Entry_1407C6030* const pFirst = rStart;
    Entry_1407C6030* const pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        const unsigned int nEntity = pEntry->nEntity;
        void* const pRegistry = pTable->pRegistry;
        Pool_140539110& tPool = ((Registry_140539110*)pRegistry)->Assure();
        Element_1407C6030& tTo = tPool.Emplace(*(entt::registry*)pRegistry, (entt::entity)nEntity);
        (*pReady)(nEntity, tFrom, tTo);
    }
}
