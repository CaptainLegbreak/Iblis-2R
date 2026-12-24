// Constructor of a 0x180-byte record: zeroes its counters, sets two -1 floats and two three-float triples from
// globals, a count of 4, and runs the element constructor over its two 12-byte slots at 0xD0.

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0

extern float g_0000000141F78F58;   // 0x0000000141F78F58
extern float g_0000000142531E90;   // 0x0000000142531E90

struct Int3_14105CD60
{
    int a, b, c;
};

struct Float3_14105CD60
{
    float x, y, z;
};

struct Pair_14105CD60
{
    int a, b;
};

struct One_14105CD60
{
    int a;
};

struct Half_14105CD60
{
    short a;
};

struct Slot_14105CD60
{
    char aData[12];
};

struct Block_14105CD60
{
    Slot_14105CD60 aSlots[2];               // 0x00
    void* pUnk18;                           // 0x18
    bool bUnk20;                            // 0x20
    Half_14105CD60 tUnk22;                  // 0x22
    void* pUnk28;                           // 0x28
    void* pUnk30;                           // 0x30

    void Init()
    {
        for (int i = 0; i < 2; ++i)
            sub_00000001402DCFB0(&aSlots[i]);
        pUnk18 = 0;
        bUnk20 = false;
        tUnk22 = Half_14105CD60();
        pUnk28 = 0;
        pUnk30 = 0;
    }
};

struct Record_14105CD60
{
    One_14105CD60 tUnk00;                   // 0x00
    Int3_14105CD60 tUnk04;                  // 0x04
    float fUnk10;                           // 0x10
    float fUnk14;                           // 0x14
    Float3_14105CD60 vUnk18;                // 0x18
    Float3_14105CD60 vUnk24;                // 0x24
    int nUnk30;                             // 0x30  not set here
    Pair_14105CD60 tUnk34;                  // 0x34
    One_14105CD60 tUnk3C;                   // 0x3C
    void* pUnk40;                           // 0x40
    void* pUnk48;                           // 0x48
    int nUnk50;                             // 0x50
    void* pUnk58;                           // 0x58
    void* pUnk60;                           // 0x60
    int nUnk68;                             // 0x68
    char aUnk6C[0x24];                      // 0x6C  not set here
    void* pUnk90;                           // 0x90
    void* pUnk98;                           // 0x98
    Pair_14105CD60 tUnkA0;                  // 0xA0
    void* pUnkA8;                           // 0xA8
    void* pUnkB0;                           // 0xB0
    void* pUnkB8;                           // 0xB8
    void* pUnkC0;                           // 0xC0
    void* pUnkC8;                           // 0xC8
    Block_14105CD60 tBlock;                 // 0xD0
    void* pUnk108;                          // 0x108
    int nUnk110;                            // 0x110
    void* pUnk118;                          // 0x118
    void* pUnk120;                          // 0x120
    void* pUnk128;                          // 0x128
    int nUnk130;                            // 0x130
    void* pUnk138;                          // 0x138
    void* pUnk140;                          // 0x140
    void* pUnk148;                          // 0x148
    int nUnk150;                            // 0x150
    void* pUnk158;                          // 0x158
    void* pUnk160;                          // 0x160
    void* pUnk168;                          // 0x168
    int nUnk170;                            // 0x170
    void* pUnk178;                          // 0x178
};

// 0x000000014105CD60
Record_14105CD60* sub_000000014105CD60(Record_14105CD60* pRecord)
{
    const Int3_14105CD60 tZero = { 0, 0, 0 };
    pRecord->tUnk04 = tZero;
    pRecord->tUnk00 = One_14105CD60();
    pRecord->fUnk10 = -1.0f;
    pRecord->fUnk14 = -1.0f;
    pRecord->tUnk34 = Pair_14105CD60();
    pRecord->tUnk3C = One_14105CD60();
    pRecord->vUnk18.x = g_0000000141F78F58;
    pRecord->vUnk18.y = g_0000000141F78F58;
    pRecord->vUnk18.z = g_0000000141F78F58;
    pRecord->vUnk24.x = g_0000000142531E90;
    pRecord->vUnk24.y = g_0000000142531E90;
    pRecord->vUnk24.z = g_0000000142531E90;
    pRecord->nUnk50 = 4;
    pRecord->pUnk58 = 0;
    pRecord->nUnk68 = 0;
    pRecord->pUnk40 = 0;
    pRecord->pUnk48 = 0;
    pRecord->pUnk60 = 0;
    pRecord->pUnk90 = 0;
    pRecord->pUnk98 = 0;
    pRecord->tUnkA0 = Pair_14105CD60();
    pRecord->pUnkA8 = 0;
    pRecord->pUnkB0 = 0;
    pRecord->pUnkB8 = 0;
    pRecord->pUnkC0 = 0;
    pRecord->pUnkC8 = 0;
    pRecord->tBlock.Init();
    pRecord->pUnk108 = 0;
    pRecord->nUnk110 = 0;
    pRecord->pUnk118 = 0;
    pRecord->pUnk120 = 0;
    pRecord->pUnk138 = 0;
    pRecord->pUnk140 = 0;
    pRecord->pUnk148 = 0;
    pRecord->nUnk150 = 0;
    pRecord->pUnk158 = 0;
    pRecord->pUnk160 = 0;
    pRecord->pUnk168 = 0;
    pRecord->nUnk170 = 0;
    pRecord->pUnk178 = 0;
    pRecord->pUnk128 = 0;
    pRecord->nUnk130 = 0;
    return pRecord;
}
