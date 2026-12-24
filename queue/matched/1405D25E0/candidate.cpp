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

void* sub_000000014066B4D0();   // 0x000000014066B4D0

int sub_000000014054AE00();   // 0x000000014054AE00
bool sub_00000001406F1DE0(void* pHandle);   // 0x00000001406F1DE0
struct Value_1406F28A0;
const Value_1406F28A0* sub_00000001406F28A0(unsigned long long nHandle);   // 0x00000001406F28A0

struct Ref_1405D25E0
{
    void* pHandle;                // 0x00
};

inline unsigned int GetEntity_1405D25E0(Ref_1405D25E0* pRef)
{
    unsigned int nEntity = 0xFFFFF;
    if (sub_00000001406F1DE0(pRef->pHandle))
        nEntity = *((unsigned int*)sub_00000001406F28A0((unsigned long long)pRef->pHandle));
    return nEntity;
}

inline bool Has_1405D25E0(Registry_1404C7FE0* pRegistry, unsigned int nHandle)
{
    unsigned long long nType = (unsigned int)sub_000000014054AE00();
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

// Returns whether the referenced entity (none when the reference is dead) lacks the component 0x14054AE00 numbers.
// 0x00000001405D25E0
bool sub_00000001405D25E0(Ref_1405D25E0* pRef)
{
    Registry_1404C7FE0* pRegistry = static_cast<Registry_1404C7FE0*>(sub_000000014066B4D0());
    return !Has_1405D25E0(pRegistry, GetEntity_1405D25E0(pRef));
}
