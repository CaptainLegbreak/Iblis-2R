#include <algorithm>

int sub_00000001405BA6B0();   // 0x00000001405BA6B0
int sub_00000001405B9B10();   // 0x00000001405B9B10

struct Member_1408B0570
{
    char aUnk00[0x20];
    int* pFirst;                            // 0x20
    int* pLast;                             // 0x28

    unsigned long long Count() const
    {
        return pLast - pFirst;
    }
};

struct Record_1408B0570
{
    char aUnk00[0x20];
    Member_1408B0570* pMember;              // 0x20
};

struct Table_1408B0570
{
    Record_1408B0570* pBegin;               // 0x00
    Record_1408B0570* pEnd;                 // 0x08

    Member_1408B0570* Get(unsigned int nIndex) const
    {
        if (nIndex < (unsigned long long)(pEnd - pBegin) && pBegin[nIndex].pMember)
            return pBegin[nIndex].pMember;
        return nullptr;
    }
};

struct Pair_1408B0570
{
    Member_1408B0570* pFirst;               // 0x00
    Member_1408B0570* pSecond;              // 0x08
    void* p10;                              // 0x10
    Member_1408B0570* pSmaller;             // 0x18
};

struct Owner_1408B0570
{
    Table_1408B0570* pTable;                // 0x00

    Pair_1408B0570 GetPair();
};

// The members at the two current indices, and the one with fewer entries; all null unless both exist.
// 0x00000001408B0570
Pair_1408B0570 Owner_1408B0570::GetPair()
{
    Table_1408B0570* pTable = this->pTable;
    Member_1408B0570* pFirst = pTable->Get(sub_00000001405BA6B0());
    Member_1408B0570* pSecond = pTable->Get(sub_00000001405B9B10());
    Member_1408B0570* pSmaller = nullptr;
    if (pSecond && pFirst)
    {
        pSmaller = std::max({ pSecond, pFirst }, [](const Member_1408B0570* pA, const Member_1408B0570* pB) {
            return pA->Count() > pB->Count();
        });
    }
    else
    {
        pSecond = nullptr;
        pFirst = nullptr;
    }
    Pair_1408B0570 tResult;
    tResult.pFirst = pFirst;
    tResult.pSecond = pSecond;
    tResult.pSmaller = pSmaller;
    return tResult;
}
