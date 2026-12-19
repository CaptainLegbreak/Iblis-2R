struct Payload_1402A5F60
{
    void* aData[0xB8 / 8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct Record_1408C5840
{
    Payload_1402A5F60 tFirst;               // 0x000
    Payload_1402A5F60 tSecond;              // 0x0B8
    Payload_1402A5F60 tThird;               // 0x170
    int aValues[8];                         // 0x228
    bool aFlags[5];                         // 0x248

    Record_1408C5840(const Record_1408C5840& other);
};

// Copy constructor: the three payloads through their own copy, then the values and the flags.
// 0x00000001408C5840
Record_1408C5840::Record_1408C5840(const Record_1408C5840& other)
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
