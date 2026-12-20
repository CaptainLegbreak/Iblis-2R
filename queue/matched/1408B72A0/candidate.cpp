// Move constructor of a record holding three names (strings with their own 0x9A-character buffers), eight ints and
// five flags.
struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Record_1408B72A0
{
    String_1402A5050 aNames0;                  // 0x000
    String_1402A5050 aNames1;                  // 0x0B8
    String_1402A5050 aNames2;                  // 0x170
    int n228;                                   // 0x228
    int n22C;                                   // 0x22C
    int n230;                                   // 0x230
    int n234;                                   // 0x234
    int n238;                                   // 0x238
    int n23C;                                   // 0x23C
    int n240;                                   // 0x240
    int n244;                                   // 0x244
    bool b248;                                  // 0x248
    bool b249;                                  // 0x249
    bool b24A;                                  // 0x24A
    bool b24B;                                  // 0x24B
    bool b24C;                                  // 0x24C

    Record_1408B72A0(Record_1408B72A0&& o);
};

// 0x00000001408B72A0
Record_1408B72A0::Record_1408B72A0(Record_1408B72A0&& o) = default;
