#pragma pack(push, 4)
struct Slot_1400DB060
{
    long long n0;                               // 0x00
    bool b8;                                    // 0x08
    bool b9;                                    // 0x09
    short wA;                                   // 0x0A
    int nC;                                     // 0x0C
    int n10;                                    // 0x10
};
#pragma pack(pop)

struct sub_00000001400DB060_Object
{
    sub_00000001400DB060_Object();   // 0x00000001400DB060

    Slot_1400DB060 aSlots[2];                   // 0x00
};

#pragma pack(push, 4)
struct Object_1400D5420
{
    Object_1400D5420();

    short w00 = 0;                              // 0x00
    bool b02 = false;                           // 0x02
    char aUnk03[0x11];                          // 0x03
    bool b14 = false;                           // 0x14
    long long n18 = -1;                         // 0x18
    bool b20 = false;                           // 0x20
    long long n24 = -1;                         // 0x24
    char aUnk2C[4];                             // 0x2C
    bool b30 = false;                           // 0x30
    char aUnk31[7];                             // 0x31
    bool b38 = false;                           // 0x38
    long long n3C = -1;                         // 0x3C
    bool b44 = false;                           // 0x44
    long long n48;                          // 0x48
    int n50;                                // 0x50
    long long n54;                          // 0x54
    char aUnk5C[4];                             // 0x5C
    long long n60;                          // 0x60
    int n68;                                // 0x68
    short w6C;                              // 0x6C
    long long n70;                          // 0x70
    bool b78;                           // 0x78
    char aUnk79[7];                             // 0x79
    long long n80;                          // 0x80
    int n88;                                // 0x88
    sub_00000001400DB060_Object oSlots;         // 0x8C
};
#pragma pack(pop)

// 0x00000001400D5420
Object_1400D5420::Object_1400D5420()
{
    n48 = 0;
    n50 = 0;
    n54 = 0;
    n60 = 0;
    n68 = 0;
    w6C = 0;
    n70 = 0;
    b78 = 0;
    n80 = 0;
    n88 = 0;
}
