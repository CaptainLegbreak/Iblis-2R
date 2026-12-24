// The type's sparse index; its dense components (0x88 bytes each) start at 0x38.
struct Index_1404FAAA0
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

struct Pool_1404FAAA0
{
    char unk0x00[0x20];
    Index_1404FAAA0* pIndex;      // 0x20
};

struct Registry_1404FAAA0
{
    Pool_1404FAAA0* pPoolsBegin;  // 0x00
    Pool_1404FAAA0* pPoolsEnd;    // 0x08
};

struct Holder_1404FAAA0
{
    Registry_1404FAAA0* pRegistry;   // 0x00
};

int sub_00000001404CED20();   // 0x00000001404CED20

// Returns the handle's component in the pool of the type that 0x1404CED20 numbers, or null.
// 0x00000001404FAAA0
void* sub_00000001404FAAA0(Holder_1404FAAA0* pHolder, unsigned int nHandle)
{
    Registry_1404FAAA0* pRegistry = pHolder->pRegistry;
    unsigned long long nType = (unsigned int)sub_00000001404CED20();
    if (nType < (unsigned long long)(pRegistry->pPoolsEnd - pRegistry->pPoolsBegin))
    {
        Index_1404FAAA0* pIndex = pRegistry->pPoolsBegin[nType].pIndex;
        if (pIndex && pIndex->Contains(nHandle))
            return pIndex->pComponents + (unsigned long long)pIndex->Slot(nHandle) * 0x88;
    }
    return nullptr;
}
