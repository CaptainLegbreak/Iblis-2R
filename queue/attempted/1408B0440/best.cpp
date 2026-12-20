#include <algorithm>

int sub_00000001405BA6B0();   // 0x00000001405BA6B0
int sub_00000001405B9C30();   // 0x00000001405B9C30

struct Member_1408B0440
{
    char aUnk00[0x20];
    int* pFirst;                            // 0x20
    int* pLast;                             // 0x28

    unsigned long long Count() const
    {
        return pLast - pFirst;
    }
};

struct Record_1408B0440
{
    char aUnk00[0x20];
    Member_1408B0440* pMember;              // 0x20
};

struct Table_1408B0440
{
    Record_1408B0440* pBegin;               // 0x00
    Record_1408B0440* pEnd;                 // 0x08

    Member_1408B0440* Get(unsigned int nIndex) const
    {
        if (nIndex < (unsigned long long)(pEnd - pBegin) && pBegin[nIndex].pMember)
            return pBegin[nIndex].pMember;
        return nullptr;
    }
};

struct Pair_1408B0440
{
    Member_1408B0440* pFirst;               // 0x00
    Member_1408B0440* pSecond;              // 0x08
    void* p10;                              // 0x10
    Member_1408B0440* pSmaller;             // 0x18
};

struct Owner_1408B0440
{
    Table_1408B0440* pTable;                // 0x00

    Pair_1408B0440 GetPair();
};

// The members at the two current indices, and the one with fewer entries; all null unless both exist.
// 0x00000001408B0440
Pair_1408B0440 Owner_1408B0440::GetPair()
{
    Table_1408B0440* pTable = this->pTable;
    Member_1408B0440* pFirst = pTable->Get(sub_00000001405BA6B0());
    Member_1408B0440* pSecond = pTable->Get(sub_00000001405B9C30());
    Member_1408B0440* pSmaller = nullptr;
    if (pSecond && pFirst)
    {
        pSmaller = std::max({ pSecond, pFirst }, [](const Member_1408B0440* pA, const Member_1408B0440* pB) {
            return pA->Count() > pB->Count();
        });
    }
    else
    {
        pSecond = nullptr;
        pFirst = nullptr;
    }
    Pair_1408B0440 tResult;
    tResult.pFirst = pFirst;
    tResult.pSecond = pSecond;
    tResult.pSmaller = pSmaller;
    return tResult;
}
