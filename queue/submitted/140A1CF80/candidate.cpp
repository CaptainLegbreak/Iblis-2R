// A call result: success, a second flag and a code.
struct Result_140A1CF80
{
    bool bOk;                   // 0x00
    bool bExtra;                // 0x01
    unsigned short n02;
    int nCode;                  // 0x04

    Result_140A1CF80() : bOk(false), bExtra(false), nCode(0) {}
};

// The 0xA0-byte description handed to the device.
struct Desc_140A1CF80
{
    char a00[0x10];
    bool bFallback;             // 0x10
    char a11[0x8F];
};

struct Device_140A1CF80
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
    virtual Result_140A1CF80 Apply();                       // 0x88
    virtual void Slot18();
    virtual Result_140A1CF80 ApplyFallback(bool bFallback); // 0x98

    char a08[0x18];
    Desc_140A1CF80 tDesc;       // 0x20

    Result_140A1CF80 Set(const Desc_140A1CF80& tNewDesc);
};

// Stores the description and applies it; when that fails, tries the fallback path; returns an empty result when
// both fail.
// 0x0000000140A1CF80
Result_140A1CF80 Device_140A1CF80::Set(const Desc_140A1CF80& tNewDesc)
{
    tDesc = tNewDesc;
    Result_140A1CF80 tResult = Apply();
    if (tResult.bOk)
        return tResult;
    tResult = ApplyFallback(tNewDesc.bFallback);
    if (tResult.bOk)
        return tResult;
    return Result_140A1CF80();
}
