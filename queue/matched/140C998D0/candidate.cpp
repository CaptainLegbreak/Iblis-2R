// Ported by tools/clone_port.py from the verified 0x0000000140C985F0 (Record_140C985F0::Record_140C985F0): the same code once relocations are masked.
// The implicit move constructor of a 0x1E8-byte record: plain members are copied, its two strings are moved.
struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014007A040
};

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014007A040
};

struct Block24_140C985F0
{
    unsigned long long a[3];
};

struct Block_140C985F0
{
    unsigned char a[0xA4];
};

struct sub_0000000140C998D0
{
    unsigned char b00;                          // 0x000
    unsigned short w02;                         // 0x002
    unsigned int n04;                           // 0x004
    unsigned short w08;                         // 0x008
    unsigned long long q10;                     // 0x010
    unsigned long long q18;                     // 0x018
    unsigned long long q20;                     // 0x020
    unsigned long long q28;                     // 0x028
    unsigned short w30;                         // 0x030
    unsigned short w32;                         // 0x032
    unsigned char b34;                          // 0x034
    unsigned char b35;                          // 0x035
    Block24_140C985F0 t38;                      // 0x038
    String_000000014005D040 sText;              // 0x050
    unsigned int n78;                           // 0x078
    String_14025D300 sName;                     // 0x080
    Block_140C985F0 t138;                       // 0x138
    unsigned int n1DC;                          // 0x1DC
    unsigned char b1E0;                         // 0x1E0
    unsigned char b1E1;                         // 0x1E1
    unsigned char b1E2;                         // 0x1E2

    sub_0000000140C998D0(sub_0000000140C998D0&& other);
};

// 0x0000000140C998D0
sub_0000000140C998D0::sub_0000000140C998D0(sub_0000000140C998D0&& other) = default;
