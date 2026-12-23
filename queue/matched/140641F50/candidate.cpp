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

void* sub_00000001406DB100();   // 0x00000001406DB100

int sub_00000001405B98D0();   // 0x00000001405B98D0
bool sub_0000000140761AE0(void* pHandle);   // 0x0000000140761AE0
struct Value_1407625A0;
const Value_1407625A0* sub_00000001407625A0(unsigned long long nHandle);   // 0x00000001407625A0

struct Ref_140641F50
{
    void* pHandle;                // 0x00
};

inline unsigned int GetEntity_140641F50(Ref_140641F50* pRef)
{
    unsigned int nEntity = 0xFFFFF;
    if (sub_0000000140761AE0(pRef->pHandle))
        nEntity = *((unsigned int*)sub_00000001407625A0((unsigned long long)pRef->pHandle));
    return nEntity;
}

inline bool Has_140641F50(Registry_140536880* pRegistry, unsigned int nHandle)
{
    unsigned long long nType = (unsigned int)sub_00000001405B98D0();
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

// Returns whether the referenced entity (none when the reference is dead) lacks the component 0x1405B98D0 numbers.
// 0x0000000140641F50
bool sub_0000000140641F50(Ref_140641F50* pRef)
{
    Registry_140536880* pRegistry = static_cast<Registry_140536880*>(sub_00000001406DB100());
    return !Has_140641F50(pRegistry, GetEntity_140641F50(pRef));
}
