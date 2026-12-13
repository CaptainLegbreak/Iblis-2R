struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141809BE8[];              // 0x0000000141809BE8
void sub_0000000140713320();   // 0x0000000140713320

struct Message_1413F62F0
{
    const void* pVtbl;                      // 0x00
    char* pText;                            // 0x08  points at aInline until it grows
    long long nTextLength;                  // 0x10
    unsigned long long nTextCapacity;       // 0x18  top bit: the buffer is the inline one
    char aInline[0x10];                     // 0x20
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    int n48;                                // 0x48
    char unk0x4C[0x50 - 0x4C];
    ProtoString_1413B9650* pName;           // 0x50
    int n58;                                // 0x58
};

// Constructor: an empty inline text buffer, empty list, the shared empty string, zeroed counters.
// 0x00000001413F62F0
Message_1413F62F0* sub_00000001413F62F0(Message_1413F62F0* pMessage)
{
    pMessage->pVtbl = g_0000000141809BE8;
    pMessage->nTextLength = 0;
    pMessage->pText = pMessage->aInline;
    pMessage->nTextCapacity = 0x800000000000000fULL;
    pMessage->aInline[0] = '\0';
    pMessage->p38 = 0;
    pMessage->p40 = 0;
    pMessage->n48 = 0;
    sub_0000000140713320();
    ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    pMessage->p30 = 0;
    pMessage->pName = pEmpty;
    pMessage->n58 = 0;
    return pMessage;
}
