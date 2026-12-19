// Ported by tools/clone_port.py from the verified 0x0000000140536880 (sub_0000000140536880): the same code once relocations are masked.
struct Index_140536880
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;   // 0x08
    unsigned int** pPagesEnd;     // 0x10
};

struct Pool_140536880
{
    char unk0x00[0x20];
    Index_140536880* pIndex;      // 0x20
};

struct Registry_140536880
{
    Pool_140536880* pPoolsBegin;  // 0x00
    Pool_140536880* pPoolsEnd;    // 0x08
};

int sub_00000001401B4200();   // 0x00000001401B4200

// Returns whether the handle has a live slot in the pool of the type that 0x1401B4200 numbers.
// 0x00000001408B1470
bool sub_00000001408B1470(Registry_140536880* pRegistry, unsigned int nHandle)
{
    unsigned long long nType = (unsigned int)sub_00000001401B4200();
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_140536880* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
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
