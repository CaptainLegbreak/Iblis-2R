struct Payload_14025E210
{
    void* aData[0xB8 / 8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct Record_140854340
{
    Payload_14025E210 tFirst;               // 0x000
    Payload_14025E210 tSecond;              // 0x0B8
    Payload_14025E210 tThird;               // 0x170
    int aValues[8];                         // 0x228
    bool aFlags[5];                         // 0x248

    Record_140854340(const Record_140854340& other);
};

// Copy constructor: the three payloads through their own copy, then the values and the flags.
// 0x0000000140854340
Record_140854340::Record_140854340(const Record_140854340& other)
    : tFirst(other.tFirst), tSecond(other.tSecond), tThird(other.tThird)
{
    for (int i = 0; i < 8; ++i)
        aValues[i] = other.aValues[i];
    aFlags[0] = other.aFlags[0];
    aFlags[1] = other.aFlags[1];
    aFlags[2] = other.aFlags[2];
    aFlags[3] = other.aFlags[3];
    aFlags[4] = other.aFlags[4];
}
