struct Descriptor_140A4BC60
{
    int nType;                              // 0x00
    unsigned char nKind;                    // 0x04
    int nBase;                              // 0x08
    unsigned char aUnknown0C[8];            // 0x0C
};
struct Table_140A4BC60
{
    unsigned char aUnknown00[0x10];
    const unsigned char* pSlots;            // 0x10
    const Descriptor_140A4BC60* pDescriptors;     // 0x18
};
struct Binding_140A4BC60
{
    unsigned char aUnknown00[8];
    void* pResource;                        // 0x08
    int nFirst;                             // 0x10
    int nSecond;                            // 0x14
};
struct Command_140A4BC60
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
    unsigned char nKind;                    // 0x08
    int nBase;                              // 0x0C
    void* pResource;                        // 0x10
    int nFirst;                             // 0x18
    int nSecond;                            // 0x1C
};
struct Arena_140A4BC60
{
    void* Allocate(int nSize, int nAlignment);   // 0x0000000140A3AA20
    unsigned char aData[8];
};
struct Object_140A4BC60
{
    unsigned char aUnknown00[0x40];
    Arena_140A4BC60 tArena;                       // 0x40
    unsigned char aRest[0x90 - 0x48];
    const Table_140A4BC60* pTable;                // 0x90
};

// Records a 0x20-byte command for the indexed slot's descriptor, carrying the binding's resource and its two values.
// 0x0000000140A4BC60
void sub_0000000140A4BC60(Object_140A4BC60* pObject, unsigned int nIndex, const Binding_140A4BC60* pBinding)
{
    const Table_140A4BC60* pTable = pObject->pTable;
    const Descriptor_140A4BC60* pDescriptor = &pTable->pDescriptors[pTable->pSlots[nIndex]];
    const int nType = pDescriptor->nType;
    Command_140A4BC60* pCommand = static_cast<Command_140A4BC60*>(pObject->tArena.Allocate(0x20, 8));
    pCommand->nType = nType;
    pCommand->nSize = 0x20;
    pCommand->nKind = pDescriptor->nKind;
    pCommand->nBase = pDescriptor->nBase;
    pCommand->pResource = pBinding->pResource;
    pCommand->nFirst = pBinding->nFirst;
    pCommand->nSecond = pBinding->nSecond;
}
