// Gives the entity its key stands for a component that holds the value.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

#include <xmmintrin.h>
struct alignas(16) Vec4_14070A960
{
    __m128 v;
    explicit Vec4_14070A960(__m128 t) : v(t) {}
    Vec4_14070A960(float a, float b, float c, float d) : v(_mm_setr_ps(a, b, c, d)) {}
};
extern const __m128 g_0000000141659A70;   // 0x0000000141659A70
struct alignas(16) Element_14070A960
{
    Vec4_14070A960 tFirst = {0.0f, 0.0f, 0.0f, 1.0f};    // 0x00
    Vec4_14070A960 tSecond = Vec4_14070A960(g_0000000141659A70);   // 0x10
    union { void* pValue = nullptr; int nValue; };       // 0x20
};

template<> template<> __declspec(noalias) Element_14070A960* std::vector<Element_14070A960>::_Emplace_reallocate<Element_14070A960>(Element_14070A960* const pWhere, Element_14070A960&& tValue);   // 0x000000014070A960
template<> template<> entt::storage_traits<entt::entity, Element_14070A960>::storage_type* entt::basic_registry<entt::entity>::assure<Element_14070A960>();   // 0x000000014058EC30
// iblis: differs EnTT's own name for it
template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001405394F0
// iblis: differs EnTT's own name for it

struct Entry_14070A510
{
    int nKey;                               // 0x00
    entt::entity nEntity;                   // 0x04
};

struct Table_14070A510
{
    void* pUnk00;                           // 0x00
    entt::registry* pRegistry;          // 0x08
    Entry_14070A510* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_14070A510* End() const { return pEntries + nEntries; }
};

struct Span_14070A510
{
    Entry_14070A510* pData;
    unsigned long long nSize;
    Entry_14070A510* begin() const { return pData; }
    Entry_14070A510* end() const { return pData + nSize; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_14070A510* Circular(Entry_14070A510* pBegin, Entry_14070A510* pEnd, Entry_14070A510* pHint, int nKey, const Table_14070A510* pTable)
{
    Entry_14070A510* p = pHint;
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

struct Visit_14070A510
{
    Table_14070A510* pTable;                // 0x00
    Entry_14070A510** ppHint;               // 0x08

    void Visit(int nKey, const int& nValue) const;
};

// 0x000000014070A510
void Visit_14070A510::Visit(int nKey, const int& nValue) const
{
    Table_14070A510* p = pTable;
    const Span_14070A510& t = reinterpret_cast<const Span_14070A510&>(p->pEntries);
    Entry_14070A510* const pHint = *ppHint;
    Entry_14070A510* pEntry = Circular(t.begin(), t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        Element_14070A960& tElement = pTable->pRegistry->emplace<Element_14070A960>(pEntry->nEntity);
        tElement.nValue = nValue;
    }
}
