struct Elem_140258960
{
    float aValues[2];
    int nValue;
};

struct Pair_140258960
{
    int nFirst;
    int nSecond;
};

struct Vec2_140258960
{
    float fX;
    float fY;
};

struct Quad_140258960
{
    int aValues[4];
};

struct Block_140258960
{
    int aValues[16];
};

struct Strc_140258960
{
    int n00;
    int n04;
    int n08;
    int n0C;
    void* p10;
    void* p18;
    int n20;
    Quad_140258960 t24;
    Elem_140258960 aElems[32];          // 0x34
    void* p1B8;
    void* p1C0;
    void* p1C8;
    int n1D0;
    void* p1D8;
    int n1E0;
    Pair_140258960 t1E4;
    void* p1F0;
    int n1F8;
    int n1FC;
    int n200;
    int n204;
    Block_140258960 t208;
    Vec2_140258960 t248;
    int n250;
    void* p258;

    Strc_140258960& operator=(const Strc_140258960& other);
};

// 0x0000000140258960
Strc_140258960& Strc_140258960::operator=(const Strc_140258960& other) = default;
