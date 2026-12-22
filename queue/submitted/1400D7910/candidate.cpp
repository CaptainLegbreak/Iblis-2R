#pragma pack(push, 4)
struct Slot_1400D7910
{
    Slot_1400D7910();   // 0x00000001400DB040

    void Reset()
    {
        n0 = -1;
        b9 = false;
        b8 = false;
        nC = 0;
        n10 = 0;
    }

    long long n0;                               // 0x00
    bool b8;                                    // 0x08
    bool b9;                                    // 0x09
    short wA;                                   // 0x0A
    int nC;                                     // 0x0C
    int n10;                                    // 0x10
};
#pragma pack(pop)

// The pair of slots, as 0x1400DB060 constructs it (inlined here).
struct Slots_1400D7910
{
    Slots_1400D7910()
    {
        for (Slot_1400D7910* pSlot = aSlots; pSlot != aSlots + 2; ++pSlot)
            pSlot->Reset();
    }

    Slot_1400D7910 aSlots[2];                   // 0x00
};

struct Quad_1400D7910 { float a, b, c, d; };

struct OptionalInt_1400D7910
{
    int nValue;                                 // 0x00, unset until bHas
    bool bHas = false;                          // 0x04
};

// A 0xB4-byte settings record (the copy assignment is 0x1400D7790), with its defaults.
struct Settings_1400D7910
{
    unsigned char n00 = 0, n01 = 0, n02 = 0;    // 0x00
    Quad_1400D7910 t04{};                       // 0x04
    unsigned char n14 = 0;                      // 0x14
    int n18 = -1, n1C = -1;                     // 0x18
    unsigned char n20 = 0;                      // 0x20
    int n24 = -1, n28 = -1;                     // 0x24
    OptionalInt_1400D7910 t2C;                  // 0x2C
    OptionalInt_1400D7910 t34;                  // 0x34
    int n3C = -1, n40 = -1;                     // 0x3C
    unsigned char n44 = 0;                      // 0x44
    unsigned long long n48 = 0;                 // 0x48
    int n50 = 0, n54 = 0, n58 = 0, n5C = 0;     // 0x50
    unsigned long long n60 = 0;                 // 0x60
    int n68 = 0;                                // 0x68
    unsigned char n6C = 0, n6D = 0;             // 0x6C
    unsigned long long n70 = 0;                 // 0x70
    unsigned char n78 = 0;                      // 0x78
    unsigned long long n80 = 0;                 // 0x80
    int n88 = 0;                                // 0x88
    Slots_1400D7910 t8C;                        // 0x8C

    Settings_1400D7910& operator=(const Settings_1400D7910& tOther);   // 0x00000001400D7790
};

struct Owner_1400D7910
{
    char pad00[0xD28];
    Settings_1400D7910 aSettings[1];            // 0xD28, 0xB8 apart

    void ResetSettings(unsigned int nIndex);
};

// Puts settings record nIndex back to its defaults.
// 0x00000001400D7910
void Owner_1400D7910::ResetSettings(unsigned int nIndex)
{
    Settings_1400D7910 tDefaults;
    aSettings[nIndex] = tDefaults;
}
