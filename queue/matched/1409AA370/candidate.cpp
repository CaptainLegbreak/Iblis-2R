// A call result: success, a second flag and a code.
struct Result_1409AA370
{
    bool bOk;                   // 0x00
    bool bExtra;                // 0x01
    unsigned short n02;
    int nCode;                  // 0x04

    Result_1409AA370() : bOk(false), bExtra(false), nCode(0) {}
};

// The 0xA0-byte description handed to the device.
struct Desc_1409AA370
{
    char a00[0x10];
    bool bFallback;             // 0x10
    char a11[0x8F];
};

struct Device_1409AA370
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual Result_1409AA370 Apply();                       // 0x88
    virtual void Slot18();
    virtual Result_1409AA370 ApplyFallback(bool bFallback); // 0x98

    char a08[0x18];
    Desc_1409AA370 tDesc;       // 0x20

    Result_1409AA370 Set(const Desc_1409AA370& tNewDesc);
};

// Stores the description and applies it; when that fails, tries the fallback path; returns an empty result when
// both fail.
// 0x00000001409AA370
Result_1409AA370 Device_1409AA370::Set(const Desc_1409AA370& tNewDesc)
{
    tDesc = tNewDesc;
    Result_1409AA370 tResult = Apply();
    if (tResult.bOk)
        return tResult;
    tResult = ApplyFallback(tNewDesc.bFallback);
    if (tResult.bOk)
        return tResult;
    return Result_1409AA370();
}
