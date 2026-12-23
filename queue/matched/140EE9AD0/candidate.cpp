struct State_0000000140EE9AD0;
typedef void (*Handler_0000000140EE9AD0)(State_0000000140EE9AD0* pState);
void sub_0000000140EEEFF0(State_0000000140EE9AD0* pState);   // 0x0000000140EEEFF0
struct EntryArray_140EECCE0;
bool sub_0000000140EECCE0(EntryArray_140EECCE0* pArray, unsigned int nNewCount);   // 0x0000000140EECCE0

struct State_0000000140EE9AD0
{
    char unk0x00[0x08];
    int n08;                                  // 0x08
    char unk0x0C[0x20 - 0x0C];
    int n20;                                  // 0x20
    char unk0x24[0x30 - 0x24];
    int n30;                                  // 0x30
    char unk0x34[0x48 - 0x34];
    int n48;                                  // 0x48
    char unk0x4C[0x60 - 0x4C];
    int n60;                                  // 0x60
    char unk0x64[0x70 - 0x64];
    Handler_0000000140EE9AD0 pfnHandler;      // 0x70
    void* p78;                                // 0x78
    int n80;                                  // 0x80
    char unk0x84[0x88 - 0x84];
    char tTable[0xA0 - 0x88];                 // 0x88
    int nA0;                                  // 0xA0
    char unk0xA4[0xB0 - 0xA4];
    int nB0;                                  // 0xB0
    char unk0xB4[0xB8 - 0xB4];
    int nTableSize;                           // 0xB8
    char unk0xBC[0xC8 - 0xBC];
    int nC8;                                  // 0xC8
    char unk0xCC[0xD4 - 0xCC];
    unsigned char nD4;                        // 0xD4
    unsigned char nD5;                        // 0xD5
    char unk0xD6[0xF8 - 0xD6];
    void* pF8;                                // 0xF8
    void* p100;                               // 0x100
};

// Resets the state: clears its counters and pointers, resizes the table and installs the default handler.
// 0x0000000140EE9AD0
void sub_0000000140EE9AD0(State_0000000140EE9AD0* pState)
{
    pState->p78 = nullptr;
    pState->n80 = 0;
    sub_0000000140EECCE0((EntryArray_140EECCE0*)pState->tTable, pState->nTableSize);
    pState->nA0 = 0;
    pState->pfnHandler = sub_0000000140EEEFF0;
    pState->nB0 = 0;
    pState->nC8 = 0;
    pState->pF8 = nullptr;
    pState->p100 = nullptr;
    pState->nD4 = 0;
    pState->nD5 = 1;
    pState->n08 = 0;
    pState->n30 = 0;
    pState->n48 = 0;
    pState->n20 = 0;
    pState->n60 = 0;
}
