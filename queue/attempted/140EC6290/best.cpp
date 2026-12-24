struct Entry_140779200
{
    unsigned char a[0xc];
};

struct TripleArray_140779200
{
    Entry_140779200* pData;     // 0x00
    unsigned int nSize;         // 0x08
    unsigned int nCount;        // 0x0C  capacity
};

bool sub_0000000140779200(TripleArray_140779200* pArray, unsigned int nCount);   // 0x0000000140779200

struct Vector3_140EC6290
{
    float x;
    float y;
    float z;
};

struct Tag_140EC6290 {};
inline void* operator new(unsigned long long, void* pMemory, Tag_140EC6290) noexcept { return pMemory; }

// Copies another array of 12-byte entries into this one; true when the sizes end up equal.
// 0x140EC6290
bool sub_0000000140EC6290(TripleArray_140779200* pThis, const TripleArray_140779200* pOther)
{
    if (pOther != pThis)
    {
        Entry_140779200* pOld = pThis->pData;
        const Vector3_140EC6290* pSource = (const Vector3_140EC6290*)pOther->pData;
        unsigned int nSize = pOther->nSize;
        if ((void*)pSource != (void*)pOld)
        {
            unsigned int i = 0;
            pThis->nSize = i;
            if (pSource && nSize)
            {
                if (nSize <= pThis->nCount || sub_0000000140779200(pThis, nSize))
                {
                    pThis->nSize = nSize;
                    Vector3_140EC6290* pDest = (Vector3_140EC6290*)pThis->pData;
                    for (; i < nSize; i++)
                    {
                        new (&pDest[i], Tag_140EC6290()) Vector3_140EC6290(pSource[i]);
                    }
                }
            }
        }
    }
    return pThis->nSize == pOther->nSize;
}
