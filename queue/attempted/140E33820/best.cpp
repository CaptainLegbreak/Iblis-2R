// Starts reading a buffer: begin, cursor, mark and end over the data, the eight weights and the settings at
// +0x40..+0x50 at their defaults, the state at +0x88 reset through 0x140E32CA0, and the two pointers cleared.
struct Weights_140E33820
{
    int n00 = 1;
    int n04 = 1;
    int n08 = 1;
    int n0C = 1;
    int n10 = 1;
    int n14 = 1;
    int n18 = 1;
    int n1C = 1;
};

struct Reader_140E33820
{
    const char* pBegin;                     // 0x00
    const char* pCursor;                    // 0x08
    const char* pMark;                      // 0x10
    const char* pEnd;                       // 0x18
    Weights_140E33820 tWeights;             // 0x20
    int n40;                                // 0x40
    int nSeed;                              // 0x44
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    char _unk0x54[0x04];
    void* p58;                              // 0x58
    char _unk0x60[0x20];
    void* p80;                              // 0x80
    char tState[0x08];                      // 0x88
};

void sub_0000000140E32CA0(void* pState);   // 0x0000000140E32CA0

// 0x0000000140E33820
void sub_0000000140E33820(Reader_140E33820* pReader, const char* pData, unsigned long long nSize)
{
    pReader->pEnd = pData + nSize;
    pReader->pMark = pData;
    pReader->pCursor = pData;
    pReader->pBegin = pData;
    pReader->n48 = 1;
    pReader->n50 = 0x10000;
    pReader->n4C = 0x10000;
    pReader->n40 = 1;
    pReader->tWeights = Weights_140E33820();
    sub_0000000140E32CA0(pReader->tState);
    pReader->nSeed = 0xFAC688;
    pReader->p58 = 0;
    pReader->p80 = 0;
}
