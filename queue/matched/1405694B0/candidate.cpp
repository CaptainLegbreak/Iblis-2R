// The type's sparse index; its dense components (0x88 bytes each) start at 0x38.
struct Index_1405694B0
{
    char unk0x00[0x08];
    unsigned int** pPagesBegin;   // 0x08
    unsigned int** pPagesEnd;     // 0x10
    char unk0x18[0x20];
    char* pComponents;            // 0x38

    bool Contains(unsigned int nHandle) const
    {
        const unsigned long long nPage = (nHandle >> 8) & 0xFFF;
        return nPage < (unsigned long long)(pPagesEnd - pPagesBegin) && pPagesBegin[nPage]
            && (pPagesBegin[nPage][nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }

    unsigned int Slot(unsigned int nHandle) const
    {
        return pPagesBegin[(nHandle >> 8) & 0xFFF][nHandle & 0xFF];
    }
};

struct Pool_1405694B0
{
    char unk0x00[0x20];
    Index_1405694B0* pIndex;      // 0x20
};

struct Registry_1405694B0
{
    Pool_1405694B0* pPoolsBegin;  // 0x00
    Pool_1405694B0* pPoolsEnd;    // 0x08
};

struct Holder_1405694B0
{
    Registry_1405694B0* pRegistry;   // 0x00
};

int sub_000000014053D5C0();   // 0x000000014053D5C0

// Returns the handle's component in the pool of the type that 0x14053D5C0 numbers, or null.
// 0x00000001405694B0
void* sub_00000001405694B0(Holder_1405694B0* pHolder, unsigned int nHandle)
{
    Registry_1405694B0* pRegistry = pHolder->pRegistry;
    unsigned long long nType = (unsigned int)sub_000000014053D5C0();
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_1405694B0* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
        if (pIndex && pIndex->Contains(nHandle))
            return pIndex->pComponents + (unsigned long long)pIndex->Slot(nHandle) * 0x88;
    }
    return nullptr;
}
