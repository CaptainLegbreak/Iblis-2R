struct D2UnitStrc;

struct BitWriter_1402E55D0
{
    void* pData;                     // 0x00
    long long nBitCount;    // 0x08
    long long nBytePos;     // 0x10
    long long nBitPos;      // 0x18
    int nError;                      // 0x20
};

extern void* g_00000001416455D0[];   // 0x00000001416455D0
struct Callback_1402E55D0
{
    void** pVtbl;
};
int sub_00000001402359F0(D2UnitStrc* pItem, BitWriter_1402E55D0* pWriter, int nA, int nB, int nC, Callback_1402E55D0* pCallback);   // 0x00000001402359F0

#pragma pack(push, 1)
struct PackedItem_1406091D0
{
    unsigned short nSize = 0;        // 0x000
    unsigned char nKind = 0;         // 0x002
    unsigned char aBytes[0x401] = {};   // 0x003, the packed item starts at the second byte
};
#pragma pack(pop)

inline unsigned long long GetBytesUsed(const BitWriter_1402E55D0* pWriter)
{
    unsigned long long nBytes = pWriter->nBytePos;
    if (pWriter->nBitPos)
        ++nBytes;
    return nBytes;
}

// Packs an item into a record of its own; the size stays 0 when it did not fit.
// 0x00000001406091D0
void sub_00000001406091D0(unsigned char nKind, D2UnitStrc* pItem, PackedItem_1406091D0* pOut)
{
    *pOut = PackedItem_1406091D0{};
    pOut->nKind = nKind;
    Callback_1402E55D0 tCallback = {g_00000001416455D0};
    BitWriter_1402E55D0 tWriter;
    tWriter.pData = &pOut->aBytes[1];
    tWriter.nBitCount = (sizeof(pOut->aBytes) - 1) * 8;
    tWriter.nBytePos = 0;
    tWriter.nBitPos = 0;
    tWriter.nError = 0;
    sub_00000001402359F0(pItem, &tWriter, 1, 1, 0, &tCallback);
    if (tWriter.nError)
        pOut->nSize = 0;
    else
        pOut->nSize = (unsigned short)GetBytesUsed(&tWriter);
}
