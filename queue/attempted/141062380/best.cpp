extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001414E2EA0

struct Entry_140E88170
{
    unsigned char a[0x4];
};
struct TripleArray_140E88170
{
    Entry_140E88170* pData;    // 0x00
    char aUnknown08[0x04];
    unsigned int nCount;        // 0x0C
};
bool sub_0000000140E88170(TripleArray_140E88170* pArray, unsigned int nCount);   // 0x0000000140E88170

struct Buffer_0000000140E88200
{
    void* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};
bool sub_0000000140E88200(Buffer_0000000140E88200* pBuffer, unsigned int nCapacity);   // 0x0000000140E88200

// A growable array (Wwise AkArray layout): data, length, reserved.
template <class T>
struct Array_141062380
{
    T* pData;                               // 0x00
    unsigned int nLength;                   // 0x08
    unsigned int nReserved;                 // 0x0C
};

inline bool ResizeIndices_141062380(Array_141062380<unsigned int>* pArray, unsigned int nSize)
{
    if (nSize > pArray->nLength)
    {
        if (!pArray->nReserved)
        {
            if (!sub_0000000140E88170((TripleArray_140E88170*)pArray, nSize))
                return false;
        }
        else if (nSize > pArray->nReserved)
        {
            unsigned int nGrow = nSize ? nSize + 8 + nSize / 2 : 8;
            if (nGrow < nSize || !sub_0000000140E88170((TripleArray_140E88170*)pArray, nGrow))
                return false;
        }
    }
    pArray->nLength = nSize;
    return true;
}

inline bool ResizeBytes_141062380(Array_141062380<unsigned char>* pArray, unsigned int nSize)
{
    if (nSize > pArray->nLength)
    {
        if (!pArray->nReserved)
        {
            if (!sub_0000000140E88200((Buffer_0000000140E88200*)pArray, nSize))
                return false;
        }
        else if (nSize > pArray->nReserved)
        {
            unsigned int nGrow = nSize ? nSize + 8 + nSize / 2 : 8;
            if (nGrow < nSize || !sub_0000000140E88200((Buffer_0000000140E88200*)pArray, nGrow))
                return false;
        }
    }
    pArray->nLength = nSize;
    return true;
}

struct Mesh_141062380
{
    char pad00[8];
    unsigned int* pIndices;                 // 0x08
    unsigned char* pFlags;                  // 0x10
    unsigned int nIndices;                  // 0x18
    int nOne;                               // 0x1C
    unsigned int nStride;                   // 0x20
    unsigned char nGroups;                  // 0x24
    char pad25[3];
    void* pGroupSource;                     // 0x28
    unsigned int nGroupCount;               // 0x30
    char pad34[4];
    Array_141062380<unsigned char> tFlags;  // 0x38
    Array_141062380<unsigned int> tIndices; // 0x48
};

// Copies the index and flag arrays into the object's own storage, points the views at them and works out how many
// groups the indices make (the source's own count when it has one, otherwise indices / stride).
// 0x0000000141062380
bool sub_0000000141062380(Mesh_141062380* pMesh, unsigned int nStride, const Array_141062380<unsigned int>* pIndices,
                          const Array_141062380<unsigned char>* pFlags)
{
    if (!ResizeIndices_141062380(&pMesh->tIndices, pIndices->nLength))
        return false;
    if (!ResizeBytes_141062380(&pMesh->tFlags, pFlags->nLength))
        return false;
    memcpy(pMesh->tIndices.pData, pIndices->pData, pMesh->tIndices.nLength * sizeof(unsigned int));
    memcpy(pMesh->tFlags.pData, pFlags->pData, pMesh->tFlags.nLength);
    pMesh->pIndices = pMesh->tIndices.pData;
    pMesh->pFlags = pMesh->tFlags.pData;
    pMesh->nIndices = pMesh->tIndices.nLength;
    pMesh->nOne = 1;
    pMesh->nStride = nStride;
    if (pMesh->pGroupSource && pMesh->nGroupCount)
        pMesh->nGroups = (unsigned char)pMesh->nGroupCount;
    else
        pMesh->nGroups = (unsigned char)(pMesh->nIndices / nStride);
    return true;
}
