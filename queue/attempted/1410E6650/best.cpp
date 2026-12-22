extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct Entry_140F0C4A0
{
    unsigned char a[0x4];
};
struct TripleArray_140F0C4A0
{
    Entry_140F0C4A0* pData;    // 0x00
    char aUnknown08[0x04];
    unsigned int nCount;        // 0x0C
};
bool sub_0000000140F0C4A0(TripleArray_140F0C4A0* pArray, unsigned int nCount);   // 0x0000000140F0C4A0

struct Buffer_0000000140F0C530
{
    void* pData;
    unsigned int nSize;
    unsigned int nCapacity;
};
bool sub_0000000140F0C530(Buffer_0000000140F0C530* pBuffer, unsigned int nCapacity);   // 0x0000000140F0C530

// A growable array (Wwise AkArray layout): data, length, reserved.
template <class T>
struct Array_1410E6650
{
    T* pData;                               // 0x00
    unsigned int nLength;                   // 0x08
    unsigned int nReserved;                 // 0x0C
};

inline bool ResizeIndices_1410E6650(Array_1410E6650<unsigned int>* pArray, unsigned int nSize)
{
    if (nSize > pArray->nLength)
    {
        if (!pArray->nReserved)
        {
            if (!sub_0000000140F0C4A0((TripleArray_140F0C4A0*)pArray, nSize))
                return false;
        }
        else if (nSize > pArray->nReserved)
        {
            unsigned int nGrow = nSize ? nSize + 8 + nSize / 2 : 8;
            if (nGrow < nSize || !sub_0000000140F0C4A0((TripleArray_140F0C4A0*)pArray, nGrow))
                return false;
        }
    }
    pArray->nLength = nSize;
    return true;
}

inline bool ResizeBytes_1410E6650(Array_1410E6650<unsigned char>* pArray, unsigned int nSize)
{
    if (nSize > pArray->nLength)
    {
        if (!pArray->nReserved)
        {
            if (!sub_0000000140F0C530((Buffer_0000000140F0C530*)pArray, nSize))
                return false;
        }
        else if (nSize > pArray->nReserved)
        {
            unsigned int nGrow = nSize ? nSize + 8 + nSize / 2 : 8;
            if (nGrow < nSize || !sub_0000000140F0C530((Buffer_0000000140F0C530*)pArray, nGrow))
                return false;
        }
    }
    pArray->nLength = nSize;
    return true;
}

struct Mesh_1410E6650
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
    Array_1410E6650<unsigned char> tFlags;  // 0x38
    Array_1410E6650<unsigned int> tIndices; // 0x48
};

// Copies the index and flag arrays into the object's own storage, points the views at them and works out how many
// groups the indices make (the source's own count when it has one, otherwise indices / stride).
// 0x00000001410E6650
bool sub_00000001410E6650(Mesh_1410E6650* pMesh, unsigned int nStride, const Array_1410E6650<unsigned int>* pIndices,
                          const Array_1410E6650<unsigned char>* pFlags)
{
    if (!ResizeIndices_1410E6650(&pMesh->tIndices, pIndices->nLength))
        return false;
    if (!ResizeBytes_1410E6650(&pMesh->tFlags, pFlags->nLength))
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
