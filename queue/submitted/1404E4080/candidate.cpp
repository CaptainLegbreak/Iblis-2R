struct LiteString_1404E4080
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1404E4080()
        : pData(aBuffer), nSize(0), nCapacity(0x800000000000000full)
    {
        *pData = 0;
    }
};

struct Vec3_1404E4080
{
    float x;
    float y;
    float z;

    Vec3_1404E4080() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct Sub16_1404E4080
{
    int n0;
    Vec3_1404E4080 v;
};

struct Sub16B_1404E4080
{
    int a[4];

    Sub16B_1404E4080() : a()
    {
        a[1] = 0;
        a[2] = 0;
        a[3] = 0;
    }
};

struct Obj_1404E4080
{
    LiteString_1404E4080 s00;   // 0x00
    int a28[2];                 // 0x28
    LiteString_1404E4080 s30;   // 0x30
    Sub16_1404E4080 t58;        // 0x58
    LiteString_1404E4080 s68;   // 0x68
    int a90[4];                 // 0x90
    Sub16B_1404E4080 tA0;       // 0xA0
    float fB0;                  // 0xB0
    float fB4;                  // 0xB4

    Obj_1404E4080();
};

// 0x00000001404E4080
Obj_1404E4080::Obj_1404E4080()
    : a28()
    , t58()
    , a90()
    , fB0(-1.0f)
    , fB4(-1.0f)
{
}
