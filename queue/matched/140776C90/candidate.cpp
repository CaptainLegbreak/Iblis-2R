// Compares two records for equality: both name strings (equal when they are the same pointer), then the two ints.

#include <cstring>

inline bool SameString_140776C90(const char* const& rpLeft, const char* const& rpRight)
{
    return rpLeft == rpRight || strcmp(rpLeft, rpRight) == 0;
}

struct Record_140776C90
{
    char unk0x00[0x10];
    const char* pName;    // 0x10
    const char* pGroup;   // 0x18
    int n20;              // 0x20
    int n24;              // 0x24
};

// 0x0000000140776C90
bool sub_0000000140776C90(const Record_140776C90* pLeft, const Record_140776C90* pRight)
{
    return SameString_140776C90(pLeft->pName, pRight->pName)
        && SameString_140776C90(pLeft->pGroup, pRight->pGroup)
        && pLeft->n20 == pRight->n20
        && pLeft->n24 == pRight->n24;
}
