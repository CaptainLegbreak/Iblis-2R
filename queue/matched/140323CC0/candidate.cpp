#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Data_140323CC0
{
    char aPad00[8];
    uint8_t nValue;     // 0x08
};

struct Node_140323CC0
{
    int nType;          // 0x00
    char aPad04[0xC];
    Data_140323CC0* pData;   // 0x10
};

struct Source_140323CC0
{
    char aPad000[0x13C];
    uint8_t nValue;     // 0x13C
};

struct Owner_140323CC0
{
    char aPad00[8];
    Node_140323CC0* pNode;        // 0x08
    char aPad10[0x10];
    Source_140323CC0* pSource;    // 0x20
};

inline Data_140323CC0* GetData_140323CC0(Node_140323CC0* pNode)
{
    D2_ASSERT(pNode);
    D2_ASSERT(pNode->nType == 2);
    return pNode->pData;
}

// Stores twice the source's byte at +0x13C into the node's data (the node must be of type 2).
// 0x0000000140323CC0
void sub_0000000140323CC0(Owner_140323CC0* pOwner)
{
    uint8_t nValue = pOwner->pSource->nValue * 2;
    GetData_140323CC0(pOwner->pNode)->nValue = nValue;
}
