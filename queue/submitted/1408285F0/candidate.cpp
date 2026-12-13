int sub_000000014053D440();   // 0x000000014053D440

struct Inner_1408285F0
{
    unsigned char pad00[0x20];              // 0x00
    int* pBegin;                            // 0x20
    int* pEnd;                              // 0x28
};

struct Entry_1408285F0
{
    unsigned char pad00[0x20];              // 0x00
    Inner_1408285F0* pInner;                // 0x20
};

struct Vector_1408285F0
{
    Entry_1408285F0* pBegin;                // 0x00
    Entry_1408285F0* pEnd;                  // 0x08
};

struct Object_1408285F0
{
    Vector_1408285F0* pEntries;             // 0x00
};

// 0x00000001408285F0
unsigned long long sub_00000001408285F0(Object_1408285F0* pObject)
{
    Vector_1408285F0* pEntries = pObject->pEntries;
    unsigned int nIndex = sub_000000014053D440();
    if (nIndex < (unsigned long long)(pEntries->pEnd - pEntries->pBegin))
    {
        Inner_1408285F0* pInner = pEntries->pBegin[nIndex].pInner;
        if (pInner)
        {
            return pInner->pEnd - pInner->pBegin;
        }
    }
    return 0;
}
