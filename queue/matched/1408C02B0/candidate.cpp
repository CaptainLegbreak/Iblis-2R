extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern int g_0000000141C48F60;   // 0x0000000141C48F60
bool sub_0000000140E6C6C0(const void* pLeft, const void* pRight);   // 0x0000000140E6C6C0
// iblis: differs here it compares the two entries' keys and its result is returned

struct Text_1408C02B0
{
    char pad00[0x10];
    int nCapacity;                          // 0x10, negative: the text is on the heap
    char pad14[0x0C];
    union
    {
        char aInline[8];                    // 0x20
        char* pHeap;                        // 0x20
    };
    const char* Get() const { return nCapacity >= 0 ? aInline : pHeap; }
};

struct Pair_1408C02B0 { int nB; int pad; int nA; };

struct Entry_1408C02B0
{
    char pad00[0x10];
    char tKey[0x10];                        // 0x10
    Pair_1408C02B0* pPairs;                 // 0x20
    unsigned int nPairs;                    // 0x28
    char pad2C[0x0C];
    int n38;                                // 0x38
    char pad3C[0x14];
    Text_1408C02B0* pName;                  // 0x50
    int n58;                                // 0x58
    int n5C;                                // 0x5C
};

inline bool HasName_1408C02B0(const Entry_1408C02B0* pEntry)
{
    const Text_1408C02B0* pName = pEntry->pName;
    if (!pName)
        return false;
    const char* szName = pName->Get();
    return szName && *szName;
}

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param3_1408C02B0 { const Entry_1408C02B0* value; };
// Equality of two entries: by key when either has a name, otherwise field by field and pair by pair.
// 0x00000001408C02B0
bool sub_00000001408C02B0(void* pUnused1, void* pUnused2, const Entry_1408C02B0* pLeft, Param3_1408C02B0 pRight_p)
{
    const Entry_1408C02B0* pRight = pRight_p.value;
    if (HasName_1408C02B0(pLeft) || HasName_1408C02B0(pRight))
        return sub_0000000140E6C6C0(pLeft->tKey, pRight->tKey);
    if (pLeft->n38 != pRight->n38)
        return false;
    bool bRight = pRight->n5C != g_0000000141C48F60;
    bool bLeft = pLeft->n5C != g_0000000141C48F60;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    if (bLeft != bRight)
        return false;
    if (pLeft->n58 != pRight->n58)
        return false;
    unsigned int nPairs = pLeft->nPairs;
    if (nPairs != pRight->nPairs)
        return false;
    for (unsigned int i = 0; i < nPairs; ++i)
    {
        if (pRight->pPairs[i].nA != pLeft->pPairs[i].nA || pLeft->pPairs[i].nB != pRight->pPairs[i].nB)
            return false;
    }
    return true;
}
