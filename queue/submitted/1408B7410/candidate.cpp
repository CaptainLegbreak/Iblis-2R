// Ported by tools/clone_port.py from the verified 0x00000001408C5840 (Record_1408C5840::Record_1408C5840): the same code once relocations are masked.
struct Payload_1402A5F60
{
    void* aData[0xB8 / 8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140088E90
};

struct sub_00000001408B7410
{
    Payload_1402A5F60 tFirst;               // 0x000
    Payload_1402A5F60 tSecond;              // 0x0B8
    Payload_1402A5F60 tThird;               // 0x170
    int aValues[8];                         // 0x228
    bool aFlags[5];                         // 0x248

    sub_00000001408B7410(const sub_00000001408B7410& other);
};

// Copy constructor: the three payloads through their own copy, then the values and the flags.
// 0x00000001408B7410
sub_00000001408B7410::sub_00000001408B7410(const sub_00000001408B7410& other)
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
