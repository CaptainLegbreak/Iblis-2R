// Move constructor of a record holding three names (strings with their own 0x9A-character buffers), eight ints and
// five flags.
struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

struct Record_140845E20
{
    String_14025D300 aNames0;                  // 0x000
    String_14025D300 aNames1;                  // 0x0B8
    String_14025D300 aNames2;                  // 0x170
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

    Record_140845E20(Record_140845E20&& o);
};

// 0x0000000140845E20
Record_140845E20::Record_140845E20(Record_140845E20&& o) = default;
