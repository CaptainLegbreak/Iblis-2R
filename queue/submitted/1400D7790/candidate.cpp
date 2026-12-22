struct Pair_1400D7790 { float a, b; };

struct OptionalInt_1400D7790
{
    int nValue;      // 0x00
    bool bHas;       // 0x04
    char pad05[3];

    OptionalInt_1400D7790& operator=(const OptionalInt_1400D7790& tOther)
    {
        if (tOther.bHas && bHas)
        {
            nValue = tOther.nValue;
            return *this;
        }
        int nNew;
        if (tOther.bHas)
            nNew = tOther.nValue;
        if (tOther.bHas)
        {
            nValue = nNew;
            bHas = true;
        }
        else if (bHas)
        {
            bHas = false;
        }
        return *this;
    }
};

struct Block_1400D7790 { int a[10]; };

struct Settings_1400D7790
{
    unsigned char n00, n01, n02;            // 0x00
    Pair_1400D7790 t04;                     // 0x04
    Pair_1400D7790 t0C;                     // 0x0C
    unsigned char n14;                      // 0x14
    int n18, n1C;                           // 0x18
    unsigned char n20;                      // 0x20
    int n24, n28;                           // 0x24
    OptionalInt_1400D7790 t2C;              // 0x2C
    OptionalInt_1400D7790 t34;              // 0x34
    int n3C, n40;                           // 0x3C
    unsigned char n44;                      // 0x44
    int n48, n4C, n50;                      // 0x48
    Pair_1400D7790 t54;                     // 0x54
    unsigned long long n60;                 // 0x60
    int n68;                                // 0x68
    unsigned char n6C, n6D;                 // 0x6C
    unsigned long long n70;                 // 0x70
    unsigned char n78;                      // 0x78
    unsigned long long n80;                 // 0x80
    int n88;                                // 0x88
    Block_1400D7790 t8C;                    // 0x8C
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_1400D7790(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// Copy assignment (memberwise; the two optional ints assign through their own operator=).
// 0x00000001400D7790
Settings_1400D7790* sub_00000001400D7790(Settings_1400D7790* pThis, const Settings_1400D7790* pOther)
{
    DroppedBuffer_1400D7790(3);
    *pThis = *pOther;
    return pThis;
}
