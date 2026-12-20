// Settings block constructor: a null pointer, then a value-initialised inner block (zeroed with
// memset by the compiler before its member initializers run) holding scalars and three 0x50-byte entries, each
// built by 0x1409716E0.

struct Params_1409716E0
{
    float fA; float fB; float fC; float fD; float fE; float fF; float fG; float fH; float fI; float fJ;
    char aPad28[0x28];
    Params_1409716E0();   // 0x00000001409716E0
    // iblis: differs constructor form of sub_00000001409716E0 (same code: sets the ten floats, returns this)
};

struct Inner_1409A0580
{
    float fScale = 10.0f;     // 0x10
    float fA = 1.0f;          // 0x14
    float fB = 1.0f;          // 0x18
    float fC = 1.0f;          // 0x1C
    float fD = 1.0f;          // 0x20
    float fE = 0.3f;          // 0x24
    float fF = 1.57f;         // 0x28
    float fG = 1.0f;          // 0x2C
    float fH = 1.0f;          // 0x30
    float fI = 5.0f;          // 0x34
    float fJ = 1.0f;          // 0x38
    float fK = 7.0f;          // 0x3C
    int nL = 0;                   // 0x40
    int nM = 1;               // 0x44
    int nN = 0;                   // 0x48
    int nO = 1;               // 0x4C
    int nP = 1;               // 0x50
    char aPad54[0xC];         // 0x54
    Params_1409716E0 aEntries[3];   // 0x60
};

struct Settings_1409A0580
{
    void* pData;              // 0x00
    int nUnknown08;           // 0x08
    int nUnknown0C;           // 0x0C
    Inner_1409A0580 tInner;   // 0x10

    Settings_1409A0580();
};

// 0x00000001409A0580
Settings_1409A0580::Settings_1409A0580() : pData(nullptr), tInner()
{
}
