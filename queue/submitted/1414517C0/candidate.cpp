struct Object_14133A700;
void sub_0000000141488190(Object_14133A700* pObject);   // 0x0000000141488190
// iblis: differs the message, by the name its constructor uses
extern const char g_00000001417339E8[];   // 0x00000001417339E8
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : pData(aBuffer), nSize(0), nCapacity(0x800000000000000Full) { *pData = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
};
struct Message_0000000141489AA0
{
    const void* pVtbl;                          // 0x00
    String_1400357E0 tName;                     // 0x08
    char a30[0xa8 - 0x30];

    __forceinline Message_0000000141489AA0() : pVtbl(g_00000001417339E8) { sub_0000000141488190(reinterpret_cast<Object_14133A700*>(this)); }
};
struct Request_1414517C0
{
    int n00 = 300000;                           // 0x00
    int n04 = 3;                                // 0x04
    int n08 = 10000;                            // 0x08
    int n0C = 300000;                           // 0x0c
    bool b10 = false;                           // 0x10
    String_1400357E0 t18;                       // 0x18
};
struct Duration_1414517C0
{
    long long nValue;                           // 0x00: nanoseconds

    __forceinline explicit Duration_1414517C0(long long nSeconds) { nValue = nSeconds > 9223372036ll ? 0x7fffffffffffffffll : nSeconds * 1000000000; }
};
struct Flag_1414517C0
{
    bool b;                                     // 0x00

    __forceinline Flag_1414517C0(bool n)
    {
        if (n)
            b = true;
        else
            b = false;
    }
};
struct Backoff_1414517C0
{
    Flag_1414517C0 b00{false};                  // 0x00
    Duration_1414517C0 n08{3};                   // 0x08
    Duration_1414517C0 n10{5};                   // 0x10
    unsigned long long n18 = 0;                 // 0x18
};
struct Table_1414517C0
{
    unsigned long long nBuckets;                // 0x00
    unsigned long long a08[4];                  // 0x08

    Table_1414517C0()
    {
        for (int i = 0; i < 4; ++i)
            a08[i] = 0;
        nBuckets = 1;
    }
};
struct Limits_1414517C0
{
    unsigned long long n00;                     // 0x00
    unsigned long long n08;                     // 0x08
    unsigned long long a10[4];                  // 0x10
    unsigned long long a30[4];                  // 0x30

    Limits_1414517C0()
    {
        for (int i = 0; i < 4; ++i)
            a10[i] = 0;
        for (int i = 0; i < 4; ++i)
            a30[i] = 0;
        n00 = 10000;
        n08 = 50000;
    }
};
struct Config_1414517C0
{
    bool b00 = true;                            // 0x000
    bool b01 = true;                            // 0x001
    int n04 = 5;                                // 0x004
    int n08 = 1000;                             // 0x008
    int n0C = 1;                                // 0x00c
    Message_0000000141489AA0 tMessage;          // 0x010
    bool bB8 = true;                            // 0x0b8
    int nBC = 5;                                // 0x0bc
    int nC0 = 2;                                // 0x0c0
    int nC4 = 5000;                             // 0x0c4
    int nC8 = 7;                                // 0x0c8
    String_1400357E0 tD0{g_0000000141568C30, 0};   // 0x0d0
    void* pF8 = nullptr;                        // 0x0f8
    bool b100 = true;                           // 0x100
    Request_1414517C0 t108;                     // 0x108
    bool b148 = true;                           // 0x148
    Backoff_1414517C0 t150;                     // 0x150
    Table_1414517C0 t170;                       // 0x170
    Table_1414517C0 t198;                       // 0x198
    int n1C0 = 4;                               // 0x1c0
    Duration_1414517C0 n1C8{300};                // 0x1c8
    bool b1D0 = false;                          // 0x1d0
    Limits_1414517C0 t1D8;                      // 0x1d8

    Config_1414517C0();
};

// The telemetry service's settings, as they are before anyone changes them.
// 0x00000001414517C0
Config_1414517C0::Config_1414517C0() {}
