// Records a command of type 0x23 that carries copies of three arrays and, for each item, the value its handle
// points at; the arrays live in the command list's data arena.
struct Arena_1409C7D30
{
    void* pPool;                    // 0x00
    void* p08;                      // 0x08
    void* pCurrent;                 // 0x10

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

struct sub_00000001409D9160_Handle
{
    void* p00;
    int* pValue;                            // 0x08
};

struct sub_00000001409D9160_Item
{
    sub_00000001409D9160_Handle* pHandle;   // 0x00
};

struct sub_00000001409D9160_Command
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
    unsigned int nFirst;                    // 0x08
    unsigned int nCount;                    // 0x0C
    void** ppPointers;                      // 0x10
    int* pFirstValues;                      // 0x18
    int* pHandleValues;                     // 0x20
    int* pSecondValues;                     // 0x28
};

struct sub_00000001409D9160_Object
{
    unsigned char aUnknown00[0x40];
    Arena_1409C7D30 tCommands;              // 0x40
    unsigned char aUnknown58[0x68 - 0x58];
    Arena_1409C7D30 tData;                  // 0x68
};

// 0x00000001409D9160
void sub_00000001409D9160(sub_00000001409D9160_Object* pObject, unsigned int nFirst, unsigned int nCount,
    sub_00000001409D9160_Item* pItems, void* const* ppPointers, const int* pFirstValues, const int* pSecondValues)
{
    sub_00000001409D9160_Command* pCommand = static_cast<sub_00000001409D9160_Command*>(pObject->tCommands.Allocate(0x30, 8));
    pCommand->nType = 0x23;
    pCommand->nSize = 0x30;
    pCommand->nFirst = nFirst;
    pCommand->nCount = nCount;
    void** ppPointerCopy = static_cast<void**>(pObject->tData.Allocate(nCount * 8, 8));
    for (unsigned int i = 0; i < nCount; ++i)
        ppPointerCopy[i] = ppPointers[i];
    pCommand->ppPointers = ppPointerCopy;
    int* pFirstCopy = static_cast<int*>(pObject->tData.Allocate(nCount * 4, 4));
    for (unsigned int i = 0; i < nCount; ++i)
        pFirstCopy[i] = pFirstValues[i];
    pCommand->pFirstValues = pFirstCopy;
    int* pHandleValues = static_cast<int*>(pObject->tData.Allocate(nCount * 4, 4));
    pCommand->pHandleValues = pHandleValues;
    int* pSecondCopy = static_cast<int*>(pObject->tData.Allocate(nCount * 4, 4));
    for (unsigned int i = 0; i < nCount; ++i)
        pSecondCopy[i] = pSecondValues[i];
    pCommand->pSecondValues = pSecondCopy;
    for (unsigned int i = 0; i < nCount; ++i)
        pHandleValues[i] = *pItems[i].pHandle->pValue;
}
