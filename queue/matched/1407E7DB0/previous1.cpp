// Compares two records for equality: both name strings (equal when they are the same pointer), then the two ints.
extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);
#pragma intrinsic(strcmp)

inline bool SameString_1407E7DB0(const char* const& rpLeft, const char* const& rpRight)
{
    return rpLeft == rpRight || strcmp(rpLeft, rpRight) == 0;
}

struct Record_1407E7DB0
{
    char unk0x00[0x10];
    const char* pName;    // 0x10
    const char* pGroup;   // 0x18
    int n20;              // 0x20
    int n24;              // 0x24
};

// 0x00000001407E7DB0
bool sub_00000001407E7DB0(const Record_1407E7DB0* pLeft, const Record_1407E7DB0* pRight)
{
    return SameString_1407E7DB0(pLeft->pName, pRight->pName)
        && SameString_1407E7DB0(pLeft->pGroup, pRight->pGroup)
        && pLeft->n20 == pRight->n20
        && pLeft->n24 == pRight->n24;
}
