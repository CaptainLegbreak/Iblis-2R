struct Entry_1407EA320
{
    unsigned char a[0xc];
};

struct TripleArray_1407EA320
{
    Entry_1407EA320* pData;     // 0x00
    unsigned int nSize;         // 0x08
    unsigned int nCount;        // 0x0C  capacity
};

bool sub_00000001407EA320(TripleArray_1407EA320* pArray, unsigned int nCount);   // 0x00000001407EA320

struct Vector3_140F4A5C0
{
    float x;
    float y;
    float z;
};

struct Tag_140F4A5C0 {};
inline void* operator new(unsigned long long, void* pMemory, Tag_140F4A5C0) noexcept { return pMemory; }

// Copies another array of 12-byte entries into this one; true when the sizes end up equal.
// 0x140F4A5C0
bool sub_0000000140F4A5C0(TripleArray_1407EA320* pThis, const TripleArray_1407EA320* pOther)
{
    if (pOther != pThis)
    {
        Entry_1407EA320* pOld = pThis->pData;
        const Vector3_140F4A5C0* pSource = (const Vector3_140F4A5C0*)pOther->pData;
        unsigned int nSize = pOther->nSize;
        if ((void*)pSource != (void*)pOld)
        {
            unsigned int i = 0;
            pThis->nSize = i;
            if (pSource && nSize)
            {
                if (nSize <= pThis->nCount || sub_00000001407EA320(pThis, nSize))
                {
                    pThis->nSize = nSize;
                    Vector3_140F4A5C0* pDest = (Vector3_140F4A5C0*)pThis->pData;
                    for (; i < nSize; i++)
                    {
                        new (&pDest[i], Tag_140F4A5C0()) Vector3_140F4A5C0(pSource[i]);
                    }
                }
            }
        }
    }
    return pThis->nSize == pOther->nSize;
}
