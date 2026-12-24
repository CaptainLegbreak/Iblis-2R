struct Arena_1409C7D30
{
    void* pPool;                    // 0x00
    void* p08;                      // 0x08
    void* pCurrent;                 // 0x10

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// A 20-byte binding record of the layout.
struct Binding_1409D9780
{
    unsigned int nSlot;                     // 0x00
    unsigned char nKind;                    // 0x04
    char a05[0x03];
    unsigned int nCount;                    // 0x08
    char a0C[0x04];
    unsigned int nIndex;                    // 0x10
};

struct Layout_1409D9780
{
    char a00[0x10];
    unsigned char* pFirstBinding;           // 0x10 (per group; group + 1 is the end)
    Binding_1409D9780* pBindings;           // 0x18
};

struct Entry_1409D9780
{
    unsigned int n00;
    unsigned int nValue;                    // 0x04
};

struct Source_1409D9780
{
    char a00[0x08];
    char (*pResources)[0x10];               // 0x08
    char a10[0x08];
    Entry_1409D9780* pEntries;              // 0x18
};

// The command recorded for one binding.
struct Command_1409D9780
{
    unsigned int nSlot;                     // 0x00
    int nSize;                              // 0x04
    unsigned char nKind;                    // 0x08
    unsigned int nCount;                    // 0x0C
    unsigned int nValue;                    // 0x10
    void* pResource;                        // 0x18
};

struct Recorder_1409D9780
{
    char a00[0x40];
    Arena_1409C7D30 tArena;                 // 0x40
    char a58[0x40];
    Layout_1409D9780* pLayout;              // 0x98
};

// Records one command per binding of the group.
// 0x00000001409D9780
void sub_00000001409D9780(Recorder_1409D9780* pThis, unsigned int nGroup, Source_1409D9780* pSource)
{
    Layout_1409D9780* pLayout = pThis->pLayout;
    Entry_1409D9780* pEntry = pSource->pEntries;
    Binding_1409D9780* pEnd = &pLayout->pBindings[pLayout->pFirstBinding[nGroup + 1]];
    for (Binding_1409D9780* pBinding = &pLayout->pBindings[pLayout->pFirstBinding[nGroup]]; pBinding != pEnd; ++pBinding, ++pEntry)
    {
        unsigned int nSlot = pBinding->nSlot;
        Command_1409D9780* pCommand = static_cast<Command_1409D9780*>(pThis->tArena.Allocate(0x20, 8));
        pCommand->nSlot = nSlot;
        pCommand->nSize = 0x20;
        pCommand->nKind = pBinding->nKind;
        pCommand->nCount = pBinding->nCount;
        pCommand->nValue = pEntry->nValue;
        pCommand->pResource = pSource->pResources[pBinding->nIndex];
    }
}
