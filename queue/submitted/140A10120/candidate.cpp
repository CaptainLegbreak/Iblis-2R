// Finds the first active rule for the parser's current state and enters it: pushes a frame recording where the
// parser was, then switches to the rule's table (1 to 3) at the rule's index. Sets an error code when no rule
// matches (0x80), the frame stack is full (0x82), the table is missing (0x8A), the index is past the table's end
// (0x83) or the table number is out of range (0x84).

struct Rule_140A10120
{
    int nTable;                             // 0x00
    int nIndex;                             // 0x04
    char pad08[0x04];
    unsigned char nState;                   // 0x0C
    char pad0D[0x03];
    bool bActive;                           // 0x10
    char pad11[0x07];
};

struct Frame_140A10120
{
    int nTable;                             // 0x00
    int nIndex;                             // 0x04
    int nCount;                             // 0x08
    char pad0C[0x04];
    Rule_140A10120* pRule;                  // 0x10
};

struct Table_140A10120
{
    void* pData;                            // 0x00
    int nLimit;                             // 0x08
    char pad0C[0x04];
};

struct Parser_140A10120
{
    char pad000[0x18];
    int nError;                             // 0x18
    char pad01C[0x1E8];
    int nTable;                             // 0x204
    void* pData;                            // 0x208
    int nIndex;                             // 0x210
    int nLimit;                             // 0x214
    unsigned char nState;                   // 0x218
    char pad219[0x07];
    bool bPending;                          // 0x220
    char pad221[0x2F];
    unsigned int nRules;                    // 0x250
    char pad254[0x04];
    Rule_140A10120* pRules;                 // 0x258
    char pad260[0x08];
    int nDepth;                             // 0x268
    int nMaxDepth;                          // 0x26C
    Frame_140A10120* pFrames;               // 0x270
    char pad278[0x08];
    Table_140A10120 aTables[3];             // 0x280, tables 1 to 3
};

// 0x0000000140A10120
void sub_0000000140A10120(Parser_140A10120* pParser)
{
    for (Rule_140A10120* pRule = pParser->pRules; pRule < pParser->pRules + pParser->nRules; ++pRule)
    {
        if (pRule->nState != pParser->nState || !pRule->bActive)
            continue;

        int nDepth = pParser->nDepth;
        if (nDepth >= pParser->nMaxDepth)
        {
            pParser->nError = 0x82;
            return;
        }
        Frame_140A10120* pFrame = &pParser->pFrames[nDepth];
        pParser->nDepth = nDepth + 1;
        pFrame->nTable = pParser->nTable;
        pFrame->nIndex = pParser->nIndex + 1;
        pFrame->nCount = 1;
        pFrame->pRule = pRule;

        int nTable = pRule->nTable;
        int nIndex = pRule->nIndex;
        if (nTable >= 1 && nTable <= 3)
        {
            Table_140A10120* pTable = &pParser->aTables[nTable - 1];
            if (!pTable->pData)
            {
                pParser->nError = 0x8A;
                pParser->bPending = false;
                return;
            }
            if (nIndex > pTable->nLimit)
            {
                pParser->nError = 0x83;
                pParser->bPending = false;
                return;
            }
            pParser->pData = pTable->pData;
            pParser->nLimit = pTable->nLimit;
            pParser->nIndex = nIndex;
            pParser->nTable = nTable;
            pParser->bPending = false;
            return;
        }
        pParser->nError = 0x84;
        pParser->bPending = false;
        return;
    }
    pParser->nError = 0x80;
}
