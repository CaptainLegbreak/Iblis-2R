// iblis: std:c++17
struct First_140934310
{
    int nKey;                               // 0x00
    int a04[0x17];                          // 0x04
};
struct Without0_140934310 {};
struct Without1_140934310 {};
struct Without2_140934310 {};

struct Entry_140934050;
struct Array_140934050;
struct Value_1409340C0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int a08[2];                             // 0x08
};
struct Entry_1409340C0
{
    int nKey;                               // 0x00
    Value_1409340C0 tValue;                 // 0x04
};
struct Vector_1409340C0
{
    Entry_1409340C0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
};
// static (non-original): whole-program optimisation knew who writes it, so it is read once before the loop and again only after
// the call that can change it.
static Vector_1409340C0* g_0000000141CFB918;   // 0x0000000141CFB918
// noalias (non-original): link-time code generation knew that it writes nothing.
__declspec(noalias) Entry_140934050* sub_0000000140934050(Array_140934050* pArray, const int* pKey);   // 0x0000000140934050
Value_1409340C0* sub_0000000140933F10(void* pUnused, const int* pKey);   // 0x0000000140933F10

struct Visit_140934310
{
    // Counts the entity under its key when the key is in the table.
    void operator()(First_140934310& tFirst) const
    {
        Vector_1409340C0* pMap = g_0000000141CFB918;
        Entry_1409340C0* const pEnd = pMap->pData + pMap->nSize;
        Entry_1409340C0* const pEntry = (Entry_1409340C0*)sub_0000000140934050((Array_140934050*)pMap, &tFirst.nKey);
        if (pEntry == pEnd || tFirst.nKey < pEntry->nKey)
            return;
        // non-original: nullptr stands for the first argument, which the callee never reads
        ++sub_0000000140933F10(nullptr, &tFirst.nKey)->n04;
    }
};

#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

// Calls the visitor for every entity that has the component and none of the three others.
// 0x0000000140934310
template void entt::basic_view<entt::entity, entt::exclude_t<Without0_140934310, Without1_140934310, Without2_140934310>, First_140934310>::traverse<First_140934310, Visit_140934310>(Visit_140934310) const;
