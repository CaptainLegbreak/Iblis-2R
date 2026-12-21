struct String_140035890;
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nRequired);   // 0x000000014005CEC0

// A string with a 0x9A-character buffer of its own; the capacity's top bit marks that buffer.
struct String_140069D50
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aBuffer[0x9B];                 // 0x18

    String_140069D50()
    {
        nSize = 0;
        pData = aBuffer;
        *pData = 0;
        nCapacity = 0x800000000000009AULL;
        sub_000000014005CEC0((String_140035890*)this, 0);
        pData[0] = 0;
        nSize = 0;
    }
};

struct Vector4_140910780
{
    float x, y, z, w;
};
static const Vector4_140910780 g_000000014165C2D0 = { -0.223775998f, 0.749460399f, -0.310436606f, -0.540243089f };   // 0x000000014165C2D0

// A block of render settings and its defaults, with a name.
struct Settings_140910780
{
    float f000 = 15.0f;                 // 0x00
    float f004 = 0.0f;                  // 0x04
    float f008 = 0.0f;                  // 0x08
    float f00C = 0.0f;                  // 0x0C
    float f010 = 0.0f;                  // 0x10
    float f014 = 0.0f;                  // 0x14
    Vector4_140910780 v018 = g_000000014165C2D0;       // 0x18
    float f028 = 0.8f;                  // 0x28
    float f02C = 0.0f;                  // 0x2C
    float f030 = 0.0f;                  // 0x30
    float f034 = 1.0f;                  // 0x34
    float f038 = 0.0f;                  // 0x38
    float f03C = 0.0f;                  // 0x3C
    float f040 = 5e+03f;                // 0x40
    float f044 = 5.0f;                  // 0x44
    float f048 = 1.0f;                  // 0x48
    float f04C = 1.0f;                  // 0x4C
    float f050 = 1.0f;                  // 0x50
    float f054 = 0.25f;                 // 0x54
    float f058 = 0.25f;                 // 0x58
    float f05C = 0.75f;                 // 0x5C
    float f060 = 0.75f;                 // 0x60
    float f064 = 0.0f;                  // 0x64
    float f068 = 0.0f;                  // 0x68
    float f06C = -1.0f;                 // 0x6C
    float f070 = 0.0f;                  // 0x70
    float f074 = 0.0f;                  // 0x74
    float f078 = 0.0f;                  // 0x78
    float f07C = 1.0f;                  // 0x7C
    float f080 = 1.0f;                  // 0x80
    float f084 = 0.0f;                  // 0x84
    float f088 = 1.0f;                  // 0x88
    float f08C = 8.0f;                  // 0x8C
    float f090 = 8.0f;                  // 0x90
    float f094 = 8.0f;                  // 0x94
    float f098 = 64.0f;                 // 0x98
    float f09C = 6.0f;                  // 0x9C
    float f0A0 = 64.0f;                 // 0xA0
    float f0A4 = 1.0f;                  // 0xA4
    float f0A8 = 1.0f;                  // 0xA8
    float f0AC = 1.0f;                  // 0xAC
    float f0B0 = 0.0f;                  // 0xB0
    float f0B4 = 0.0f;                  // 0xB4
    float f0B8 = 0.0f;                  // 0xB8
    float f0BC = 0.0f;                  // 0xBC
    float f0C0 = 0.5f;                  // 0xC0
    float f0C4 = 0.6f;                  // 0xC4
    float f0C8 = 0.75f;                 // 0xC8
    float f0CC = 15.0f;                 // 0xCC
    float f0D0 = 1.0f;                  // 0xD0
    float f0D4 = 0.3f;                  // 0xD4
    float f0D8 = 0.05f;                 // 0xD8
    float f0DC = 0.25f;                 // 0xDC
    float f0E0 = 0.25f;                 // 0xE0
    float f0E4 = 0.5f;                  // 0xE4
    float f0E8 = 0.0f;                  // 0xE8
    float f0EC = 0.0f;                  // 0xEC
    float f0F0 = 0.0f;                  // 0xF0
    float f0F4 = 0.0f;                  // 0xF4
    float f0F8 = 0.0f;                  // 0xF8
    float f0FC = 0.0f;                  // 0xFC
    float f100 = 0.0f;                  // 0x100
    float f104 = 0.0f;                  // 0x104
    float f108 = 0.0f;                  // 0x108
    float f10C = 0.0f;                  // 0x10C
    String_140069D50 sName;             // 0x110
    void* p1C8 = nullptr;               // 0x1C8
    float f1D0 = 750.0f;                // 0x1D0
    float f1D4 = 0.5f;                  // 0x1D4
    float f1D8 = 4.0f;                  // 0x1D8
    float f1DC = 1.0f;                  // 0x1DC
    void* p1E0 = nullptr;               // 0x1E0

    Settings_140910780();
};

// 0x0000000140910780
Settings_140910780::Settings_140910780()
{
}
