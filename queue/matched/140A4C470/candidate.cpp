struct Arena_140A3AA20
{
    void* pPool;                    // 0x00
    void* p08;                      // 0x08
    void* pCurrent;                 // 0x10

    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// A 20-byte binding record of the layout.
struct Binding_140A4C470
{
    unsigned int nSlot;                     // 0x00
    unsigned char nKind;                    // 0x04
    char a05[0x03];
    unsigned int nCount;                    // 0x08
    char a0C[0x04];
    unsigned int nIndex;                    // 0x10
};

struct Layout_140A4C470
{
    char a00[0x10];
    unsigned char* pFirstBinding;           // 0x10 (per group; group + 1 is the end)
    Binding_140A4C470* pBindings;           // 0x18
};

struct Entry_140A4C470
{
    unsigned int n00;
    unsigned int nValue;                    // 0x04
};

struct Source_140A4C470
{
    char a00[0x08];
    char (*pResources)[0x10];               // 0x08
    char a10[0x08];
    Entry_140A4C470* pEntries;              // 0x18
};

// The command recorded for one binding.
struct Command_140A4C470
{
    unsigned int nSlot;                     // 0x00
    int nSize;                              // 0x04
    unsigned char nKind;                    // 0x08
    unsigned int nCount;                    // 0x0C
    unsigned int nValue;                    // 0x10
    void* pResource;                        // 0x18
};

struct Recorder_140A4C470
{
    char a00[0x40];
    Arena_140A3AA20 tArena;                 // 0x40
    char a58[0x40];
    Layout_140A4C470* pLayout;              // 0x98
};

// Records one command per binding of the group.
// 0x0000000140A4C470
void sub_0000000140A4C470(Recorder_140A4C470* pThis, unsigned int nGroup, Source_140A4C470* pSource)
{
    Layout_140A4C470* pLayout = pThis->pLayout;
    Entry_140A4C470* pEntry = pSource->pEntries;
    Binding_140A4C470* pEnd = &pLayout->pBindings[pLayout->pFirstBinding[nGroup + 1]];
    for (Binding_140A4C470* pBinding = &pLayout->pBindings[pLayout->pFirstBinding[nGroup]]; pBinding != pEnd; ++pBinding, ++pEntry)
    {
        unsigned int nSlot = pBinding->nSlot;
        Command_140A4C470* pCommand = static_cast<Command_140A4C470*>(pThis->tArena.Allocate(0x20, 8));
        pCommand->nSlot = nSlot;
        pCommand->nSize = 0x20;
        pCommand->nKind = pBinding->nKind;
        pCommand->nCount = pBinding->nCount;
        pCommand->nValue = pEntry->nValue;
        pCommand->pResource = pSource->pResources[pBinding->nIndex];
    }
}
