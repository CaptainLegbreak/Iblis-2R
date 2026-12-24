// Gives the entity its key stands for a component that holds the value.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

#include <xmmintrin.h>
struct alignas(16) Vec4_14069AD10
{
    __m128 v;
    explicit Vec4_14069AD10(__m128 t) : v(t) {}
    Vec4_14069AD10(float a, float b, float c, float d) : v(_mm_setr_ps(a, b, c, d)) {}
};
extern const __m128 g_0000000141577CC0;   // 0x0000000141577CC0
struct alignas(16) Element_14069AD10
{
    Vec4_14069AD10 tFirst = {0.0f, 0.0f, 0.0f, 1.0f};    // 0x00
    Vec4_14069AD10 tSecond = Vec4_14069AD10(g_0000000141577CC0);   // 0x10
    union { void* pValue = nullptr; int nValue; };       // 0x20
};

template<> template<> __declspec(noalias) Element_14069AD10* std::vector<Element_14069AD10>::_Emplace_reallocate<Element_14069AD10>(Element_14069AD10* const pWhere, Element_14069AD10&& tValue);   // 0x000000014069AD10
template<> template<> entt::storage_traits<entt::entity, Element_14069AD10>::storage_type* entt::basic_registry<entt::entity>::assure<Element_14069AD10>();   // 0x0000000140520260
// iblis: differs EnTT's own name for it
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

struct Entry_14069A8C0
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14069A8C0
{
    void* pUnk00;                           // 0x00
    entt::registry* pRegistry;          // 0x08
    Entry_14069A8C0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14069A8C0* End() const { return pEntries + nEntries; }
};

struct Span_14069A8C0
{
    Entry_14069A8C0* pData;
    unsigned long long nSize;
    Entry_14069A8C0* begin() const { return pData; }
    Entry_14069A8C0* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14069A8C0* Circular(Entry_14069A8C0* pBegin, Entry_14069A8C0* pEnd, Entry_14069A8C0* pHint, int nKey, const Table_14069A8C0* pTable)
{
    Entry_14069A8C0* p = pHint;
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

struct Visit_14069A8C0
{
    Table_14069A8C0* pTable;                // 0x00
    Entry_14069A8C0** ppHint;               // 0x08

    void Visit(int nKey, const int& nValue) const;
};

// 0x000000014069A8C0
void Visit_14069A8C0::Visit(int nKey, const int& nValue) const
{
    Table_14069A8C0* p = pTable;
    const Span_14069A8C0& t = reinterpret_cast<const Span_14069A8C0&>(p->pEntries);
    Entry_14069A8C0* const pHint = *ppHint;
    Entry_14069A8C0* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        Element_14069AD10& tElement = pTable->pRegistry->emplace<Element_14069AD10>(pEntry->nEntity);
        tElement.nValue = nValue;
    }
}
