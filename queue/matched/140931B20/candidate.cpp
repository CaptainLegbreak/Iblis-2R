extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern int g_0000000141D38140;   // 0x0000000141D38140
bool sub_0000000140EF09F0(const void* pLeft, const void* pRight);   // 0x0000000140EF09F0
// iblis: differs here it compares the two entries' keys and its result is returned

struct Text_140931B20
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

struct Pair_140931B20 { int nB; int pad; int nA; };

struct Entry_140931B20
{
    char pad00[0x10];
    char tKey[0x10];                        // 0x10
    Pair_140931B20* pPairs;                 // 0x20
    unsigned int nPairs;                    // 0x28
    char pad2C[0x0C];
    int n38;                                // 0x38
    char pad3C[0x14];
    Text_140931B20* pName;                  // 0x50
    int n58;                                // 0x58
    int n5C;                                // 0x5C
};

inline bool HasName_140931B20(const Entry_140931B20* pEntry)
{
    const Text_140931B20* pName = pEntry->pName;
    if (!pName)
        return false;
    const char* szName = pName->Get();
    return szName && *szName;
}

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param3_140931B20 { const Entry_140931B20* value; };
// Equality of two entries: by key when either has a name, otherwise field by field and pair by pair.
// 0x0000000140931B20
bool sub_0000000140931B20(void* pUnused1, void* pUnused2, const Entry_140931B20* pLeft, Param3_140931B20 pRight_p)
{
    const Entry_140931B20* pRight = pRight_p.value;
    if (HasName_140931B20(pLeft) || HasName_140931B20(pRight))
        return sub_0000000140EF09F0(pLeft->tKey, pRight->tKey);
    if (pLeft->n38 != pRight->n38)
        return false;
    bool bRight = pRight->n5C != g_0000000141D38140;
    bool bLeft = pLeft->n5C != g_0000000141D38140;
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
