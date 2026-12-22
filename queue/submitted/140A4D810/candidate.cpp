// Records a set-vertex-buffers command (type 0x23, 0x30 bytes) into the command list, with copies of the native
// buffer, stride and offset arrays in the list's data area and each buffer's id read from its wrapper.
struct Arena_140A3AA20
{
    unsigned char aUnknown[0x28];

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

struct Buffer_140A4D810
{
    void* pVtbl;                            // 0x00
    unsigned int* pId;                      // 0x08
};

struct Command_140A4D810
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
    unsigned int nStart;                    // 0x08
    unsigned int nCount;                    // 0x0C
    void** ppNative;                        // 0x10
    unsigned int* pStrides;                 // 0x18
    unsigned int* pIds;                     // 0x20
    unsigned int* pOffsets;                 // 0x28
};

struct List_140A4D810
{
    unsigned char aUnknown00[0x20];
    Arena_140A3AA20 tCommands;              // 0x20
    Arena_140A3AA20 tData;                  // 0x48
};

template <class T> inline T* CopyArray_140A4D810(Arena_140A3AA20* pArena, const T* pSource, unsigned int nCount)
{
    T* p = static_cast<T*>(pArena->Allocate(nCount * sizeof(T), sizeof(T)));
    for (unsigned int i = 0; i < nCount; ++i)
        p[i] = pSource[i];
    return p;
}

// 0x0000000140A4D810
void sub_0000000140A4D810(List_140A4D810* pList, unsigned int nStart, unsigned int nCount, Buffer_140A4D810* const* ppBuffers,
                          void* const* ppNative, const unsigned int* pStrides, const unsigned int* pOffsets)
{
    Command_140A4D810* pCommand = static_cast<Command_140A4D810*>(pList->tCommands.Allocate(0x30, 8));
    pCommand->nType = 0x23;
    pCommand->nSize = 0x30;
    pCommand->nStart = nStart;
    pCommand->nCount = nCount;
    pCommand->ppNative = CopyArray_140A4D810(&pList->tData, ppNative, nCount);
    pCommand->pStrides = CopyArray_140A4D810(&pList->tData, pStrides, nCount);
    unsigned int* pIds = static_cast<unsigned int*>(pList->tData.Allocate(nCount * 4, 4));
    pCommand->pIds = pIds;
    pCommand->pOffsets = CopyArray_140A4D810(&pList->tData, pOffsets, nCount);
    for (unsigned int i = 0; i < nCount; ++i)
        pIds[i] = *ppBuffers[i]->pId;
}
