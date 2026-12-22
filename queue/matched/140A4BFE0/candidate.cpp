struct Arena_140A3AA20
{
    void* pPool;                    // 0x00
    void* p08;                      // 0x08
    void* pCurrent;                 // 0x10

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// The command recorded for a list of resources: each resource with a value of its own.
struct Command_140A4BFE0
{
    unsigned int nType;                     // 0x00
    int nSize;                              // 0x04
    unsigned int nCount;                    // 0x08
    void** ppItems;                         // 0x10
    unsigned int* pValues;                  // 0x18
};

struct Recorder_140A4BFE0
{
    char a00[0x40];
    Arena_140A3AA20 tArena;                 // 0x40, the commands
    char a58[0x10];
    Arena_140A3AA20 tData;                  // 0x68, the commands' arrays
};

// Records command 0x24 with copies of the resources and their values.
// 0x0000000140A4BFE0
void sub_0000000140A4BFE0(Recorder_140A4BFE0* pThis, unsigned int nCount, void* const* ppItems, const unsigned int* pValues)
{
    Command_140A4BFE0* pCommand = static_cast<Command_140A4BFE0*>(pThis->tArena.Allocate(0x20, 8));
    pCommand->nType = 0x24;
    pCommand->nSize = 0x20;
    pCommand->nCount = nCount;
    void** ppCopy = static_cast<void**>(pThis->tData.Allocate(nCount * 8, 8));
    for (unsigned int i = 0; i < nCount; ++i)
        ppCopy[i] = ppItems[i];
    pCommand->ppItems = ppCopy;
    unsigned int* pCopy = static_cast<unsigned int*>(pThis->tData.Allocate(nCount * 4, 4));
    for (unsigned int i = 0; i < nCount; ++i)
        pCopy[i] = pValues[i];
    pCommand->pValues = pCopy;
}
