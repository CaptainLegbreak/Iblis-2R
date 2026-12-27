// iblis: eh:sc
// Compresses a block with a Huffman coder.

struct Slot_140AAD6B0
{
    char unk0x00[0x28];

    Slot_140AAD6B0();   // 0x00000001400A0110
    ~Slot_140AAD6B0() noexcept(false);   // 0x0000000140AA8310
};

// A list's end: both links point at itself, the forward one with bit 0 set.
struct Link_140AAD550
{
    Link_140AAD550* pPrevious;      // 0x00
    unsigned long long nNext;       // 0x08

    Link_140AAD550() { pPrevious = this; nNext = reinterpret_cast<unsigned long long>(this) | 1; }
};

struct List_140AAD6B0
{
    int nOffset;                    // 0x00
    Link_140AAD550 tEnd;            // 0x08

    List_140AAD6B0() : nOffset(0) {}
    ~List_140AAD6B0();   // 0x0000000140AA8360
};

// The coder: 515 tree nodes, their two lists and the code table.
struct Table_140AAD6B0
{
    int unk0x00;                    // +0x00
    int bFirst;                     // +0x04
    Slot_140AAD6B0 aSlots[0x203];   // +0x08
    List_140AAD6B0 tFirst;          // +0x5080
    List_140AAD6B0 tSecond;         // +0x5098
    int nNodes;                     // +0x50B0
    char aCodes[0x58D0 - 0x50B4];   // +0x50B4

    Table_140AAD6B0() { bFirst = 1; nNodes = 0; }
    ~Table_140AAD6B0() noexcept {}
};

// The class in use; its own destructor (which has nothing to add) is the one the unwinder calls.
struct Coder_140AAD550 : Table_140AAD6B0
{
};

struct BitOutput_140AAD550
{
    unsigned char* pData;           // 0x00
    unsigned int nSize;             // 0x08
    unsigned char* pCurrent;        // 0x10
    unsigned long long nBits;       // 0x18

    BitOutput_140AAD550(unsigned char* p, unsigned int n) { pData = pCurrent = p; nSize = n; nBits = 0; }
};

// The kind of data in a block, passed around as a small class.
struct Type_140AAD550
{
    unsigned char nType;

    Type_140AAD550(unsigned char n) : nType(n) {}
};

unsigned int sub_0000000140AAC160(Table_140AAD6B0* pTable, BitOutput_140AAD550* pOutput, const unsigned char* pInput, int nInput, Type_140AAD550 tType);   // 0x0000000140AAC160

// Compresses the input into the output buffer and gives back the size it takes. True when it fits.
// 0x0000000140AAD550
int sub_0000000140AAD550(unsigned char* pOutput, unsigned int* pnOutput, const unsigned char* pInput, int nInput, const unsigned char& nType)
{
    const unsigned int nCapacity = *pnOutput;
    BitOutput_140AAD550 tOutput(pOutput, nCapacity);
    Coder_140AAD550 tTable;
    const unsigned char nKind = nType;
    *pnOutput = sub_0000000140AAC160(&tTable, &tOutput, pInput, nInput, nKind);
    return *pnOutput <= nCapacity;
}
