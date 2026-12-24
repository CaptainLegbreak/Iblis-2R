#include <cstring>
// Looks a character code (0..255) up in the face's code table and, when it is there, fetches the entry's data
// through the stream callback at +0x380, returning the block as [begin, end) (and a cursor at begin). Returns 0, a
// callback error, or 0x12 when the code has no entry.
typedef unsigned short (*MapCode_140983EC0)(unsigned int nCode);

struct Table_140983EC0
{
    char pad000[0x20];
    unsigned int nCount;                    // 0x020
    char pad024[0x4D8 - 0x24];
    unsigned short* pCodes;                 // 0x4D8
    char pad4E0[0x10E8 - 0x4E0];
    MapCode_140983EC0* pMapCode;            // 0x10E8
};

struct Block_140983EC0
{
    void* p00;                              // 0x00
    unsigned char* pBegin;                  // 0x08
    unsigned char* pEnd;                    // 0x10
    unsigned char* pCursor;                 // 0x18
};

typedef int (*Fetch_140983EC0)(void* pStream, int nIndex, unsigned char** ppData, unsigned int* pSize);

struct Face_140983EC0
{
    char pad000[0x08];
    void* pStream;                          // 0x008
    char pad010[0x320 - 0x10];
    Table_140983EC0* pTable;                // 0x320
    char pad328[0x380 - 0x328];
    Fetch_140983EC0 pfnFetch;               // 0x380
};

inline int FindCode_140983EC0(Table_140983EC0* pTable, unsigned int nCode)
{
    if (!pTable->pCodes || nCode > 0xFF)
        return -1;
    unsigned short nMapped = (*pTable->pMapCode)(nCode);
    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        if (pTable->pCodes[i] == nMapped)
            return (int)i;
    }
    return -1;
}

// 0x0000000140983EC0
int sub_0000000140983EC0(Face_140983EC0* pFace, unsigned int nCode, Block_140983EC0* pBlock)
{
    memset(pBlock, 0, sizeof(*pBlock));
    int nIndex = FindCode_140983EC0(pFace->pTable, nCode);
    if (nIndex < 0)
        return 0x12;
    unsigned char* pData;
    unsigned int nSize;
    int nError = pFace->pfnFetch(pFace->pStream, nIndex, &pData, &nSize);
    if (nError)
        return nError;
    pBlock->pBegin = pData;
    pBlock->pEnd = pData + nSize;
    pBlock->pCursor = pData;
    return 0;
}
