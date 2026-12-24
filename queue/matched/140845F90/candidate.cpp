// Ported by tools/clone_port.py from the verified 0x0000000140854340 (Record_140854340::Record_140854340): the same code once relocations are masked.
struct Payload_14025E210
{
    void* aData[0xB8 / 8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x000000014007A040
};

struct sub_0000000140845F90
{
    Payload_14025E210 tFirst;               // 0x000
    Payload_14025E210 tSecond;              // 0x0B8
    Payload_14025E210 tThird;               // 0x170
    int aValues[8];                         // 0x228
    bool aFlags[5];                         // 0x248

    sub_0000000140845F90(const sub_0000000140845F90& other);
};

// Copy constructor: the three payloads through their own copy, then the values and the flags.
// 0x0000000140845F90
sub_0000000140845F90::sub_0000000140845F90(const sub_0000000140845F90& other)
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
