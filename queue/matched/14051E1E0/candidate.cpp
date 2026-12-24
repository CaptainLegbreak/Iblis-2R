typedef unsigned long long size_t;

int sub_00000001404DA320();   // 0x00000001404DA320

// Sparse storage for one component type: pages of 256 slots, a slot of 0xFFFFF is empty.
struct Storage_14051E1E0
{
    void* p00;
    unsigned int** pPagesBegin;             // 0x08
    unsigned int** pPagesEnd;               // 0x10
};

struct Pool_14051E1E0
{
    char pad00[0x20];
    Storage_14051E1E0* pStorage;            // 0x20
};

struct Registry_14051E1E0
{
    Pool_14051E1E0* pPoolsBegin;            // 0x00
    Pool_14051E1E0* pPoolsEnd;              // 0x08
};

// Whether the entity has a component of the type 0x1404DA320 names.
// 0x14051E1E0
bool sub_000000014051E1E0(Registry_14051E1E0* pThis, unsigned int nEntity)
{
    size_t nType = (unsigned int)sub_00000001404DA320();
    if (nType < (size_t)(pThis->pPoolsEnd - pThis->pPoolsBegin))
    {
        Storage_14051E1E0* pStorage = pThis->pPoolsBegin[nType].pStorage;
        if (pStorage)
        {
            size_t nPage = (nEntity >> 8) & 0xFFF;
            if (nPage < (size_t)(pStorage->pPagesEnd - pStorage->pPagesBegin))
            {
                unsigned int* pPage = pStorage->pPagesBegin[nPage];
                if (pPage && (pPage[nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF)
                    return true;
            }
        }
    }
    return false;
}
