struct Timestamp_140152CC0
{
    unsigned long long nNanoseconds;
    Timestamp_140152CC0(unsigned long long n) : nNanoseconds(n) {}
};
Timestamp_140152CC0 sub_0000000140152CC0();   // 0x0000000140152CC0

struct String_140C10EC0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    String_140C10EC0()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct Object_140C10EC0
{
    Timestamp_140152CC0 tTime;              // 0x00
    bool b08;                               // 0x08
    char _unk0x09[0x0F];
    String_140C10EC0 tFirst;                // 0x18
    String_140C10EC0 tSecond;               // 0x40
    char _unk0x68[0x08];
    bool b70;                               // 0x70
    char _unk0x71[0x2F];
    bool bA0;                               // 0xA0
    char _unk0xA1[0x0F];
    bool bB0;                               // 0xB0
    char _unk0xB1[0x0F];
    bool bC0;                               // 0xC0
    char _unk0xC1[0x0F];
    bool bD0;                               // 0xD0
    char _unk0xD1[0x0F];
    bool bE0;                               // 0xE0

    Object_140C10EC0();
};

// Stamps the current time, then sets up two empty strings and clears the flags.
// 0x0000000140C10EC0
Object_140C10EC0::Object_140C10EC0()
    : tTime(sub_0000000140152CC0()), b08(false), b70(false), bA0(false), bB0(false), bC0(false), bD0(false), bE0(false)
{
}
