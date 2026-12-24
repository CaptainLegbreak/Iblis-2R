struct Descriptor_1409D98E0
{
    int nType;                              // 0x00
    unsigned char nKind;                    // 0x04
    int nBase;                              // 0x08
    unsigned char aUnknown0C[8];            // 0x0C
};
struct Table_1409D98E0
{
    unsigned char aUnknown00[0x10];
    const unsigned char* pSlots;            // 0x10
    const Descriptor_1409D98E0* pDescriptors;     // 0x18
};
struct Binding_1409D98E0
{
    unsigned char aUnknown00[8];
    void* pResource;                        // 0x08
    int nFirst;                             // 0x10
    int nSecond;                            // 0x14
};
struct Command_1409D98E0
{
    int nType;                              // 0x00
    int nSize;                              // 0x04
    unsigned char nKind;                    // 0x08
    int nBase;                              // 0x0C
    void* pResource;                        // 0x10
    int nFirst;                             // 0x18
    int nSecond;                            // 0x1C
};
struct Arena_1409D98E0
{
    void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
    unsigned char aData[8];
};
struct Object_1409D98E0
{
    unsigned char aUnknown00[0x40];
    Arena_1409D98E0 tArena;                       // 0x40
    unsigned char aRest[0x98 - 0x48];
    const Table_1409D98E0* pTable;                // 0x98
};

// Records a 0x20-byte command for the indexed slot's descriptor, carrying the binding's resource and its two values.
// 0x00000001409D98E0
void sub_00000001409D98E0(Object_1409D98E0* pObject, unsigned int nIndex, const Binding_1409D98E0* pBinding)
{
    const Table_1409D98E0* pTable = pObject->pTable;
    const Descriptor_1409D98E0* pDescriptor = &pTable->pDescriptors[pTable->pSlots[nIndex]];
    const int nType = pDescriptor->nType;
    Command_1409D98E0* pCommand = static_cast<Command_1409D98E0*>(pObject->tArena.Allocate(0x20, 8));
    pCommand->nType = nType;
    pCommand->nSize = 0x20;
    pCommand->nKind = pDescriptor->nKind;
    pCommand->nBase = pDescriptor->nBase;
    pCommand->pResource = pBinding->pResource;
    pCommand->nFirst = pBinding->nFirst;
    pCommand->nSecond = pBinding->nSecond;
}
