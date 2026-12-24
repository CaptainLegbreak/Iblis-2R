int sub_00000001404CEBA0();   // 0x00000001404CEBA0

struct Inner_1407B74F0
{
    unsigned char pad00[0x20];              // 0x00
    int* pBegin;                            // 0x20
    int* pEnd;                              // 0x28
};

struct Entry_1407B74F0
{
    unsigned char pad00[0x20];              // 0x00
    Inner_1407B74F0* pInner;                // 0x20
};

struct Vector_1407B74F0
{
    Entry_1407B74F0* pBegin;                // 0x00
    Entry_1407B74F0* pEnd;                  // 0x08
};

struct Object_1407B74F0
{
    Vector_1407B74F0* pEntries;             // 0x00
};

// 0x00000001407B74F0
unsigned long long sub_00000001407B74F0(Object_1407B74F0* pObject)
{
    Vector_1407B74F0* pEntries = pObject->pEntries;
    unsigned int nIndex = sub_00000001404CEBA0();
    if (nIndex < (unsigned long long)(pEntries->pEnd - pEntries->pBegin))
    {
        Inner_1407B74F0* pInner = pEntries->pBegin[nIndex].pInner;
        if (pInner)
        {
            return pInner->pEnd - pInner->pBegin;
        }
    }
    return 0;
}
