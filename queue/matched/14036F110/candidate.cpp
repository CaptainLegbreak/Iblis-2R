#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Data_14036F110
{
    char aPad00[8];
    uint8_t nValue;     // 0x08
};

struct Node_14036F110
{
    int nType;          // 0x00
    char aPad04[0xC];
    Data_14036F110* pData;   // 0x10
};

struct Source_14036F110
{
    char aPad000[0x13C];
    uint8_t nValue;     // 0x13C
};

struct Owner_14036F110
{
    char aPad00[8];
    Node_14036F110* pNode;        // 0x08
    char aPad10[0x10];
    Source_14036F110* pSource;    // 0x20
};

inline Data_14036F110* GetData_14036F110(Node_14036F110* pNode)
{
    D2_ASSERT(pNode);
    D2_ASSERT(pNode->nType == 2);
    return pNode->pData;
}

// Stores twice the source's byte at +0x13C into the node's data (the node must be of type 2).
// 0x000000014036F110
void sub_000000014036F110(Owner_14036F110* pOwner)
{
    uint8_t nValue = pOwner->pSource->nValue * 2;
    GetData_14036F110(pOwner->pNode)->nValue = nValue;
}
