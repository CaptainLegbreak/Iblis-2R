// Ported by tools/clone_port.py from the verified 0x00000001404C7FE0 (sub_00000001404C7FE0): the same code once relocations are masked.
struct Index_1404C7FE0
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;   // 0x08
    unsigned int** pPagesEnd;     // 0x10
};

struct Pool_1404C7FE0
{
    char unk0x00[0x20];
    Index_1404C7FE0* pIndex;      // 0x20
};

struct Registry_1404C7FE0
{
    Pool_1404C7FE0* pPoolsBegin;  // 0x00
    Pool_1404C7FE0* pPoolsEnd;    // 0x08
};

int sub_0000000140178190();   // 0x0000000140178190

// Returns whether the handle has a live slot in the pool of the type that 0x1404CEBA0 numbers.
// 0x0000000140177460
bool sub_0000000140177460(Registry_1404C7FE0* pRegistry, unsigned int nHandle)
{
    unsigned long long nType = (unsigned int)sub_0000000140178190();
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_1404C7FE0* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
        if (pIndex)
        {
            const unsigned long long nPage = (nHandle >> 8) & 0xFFF;
            if (nPage < (unsigned long long)(pIndex->pPagesEnd - pIndex->pPagesBegin))
            {
                const unsigned int* pSlots = pIndex->pPagesBegin[nPage];
                if (pSlots && (pSlots[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
                    return true;
            }
        }
    }
    return false;
}
