extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// 0x0000000140CB8D70  constructor: the base object, then the lists, maps and flags of this class cleared
struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    InlineString16();   // 0x000000014005EF60
};

extern const char g_000000014173EAC0[];   // 0x000000014173EAC0

struct Base_14066E350
{
    const void* pVtbl;                      // 0x00
    char pad08[0x48];
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    char pad52[0x36];

    Base_14066E350();   // 0x0000000140666EE0
};

struct Middle_14066E350 : Base_14066E350
{
    Middle_14066E350() { pVtbl = g_000000014173EAC0; }
};

struct Object_14066E350 : Middle_14066E350
{
    int n88;                                // 0x088
    bool b8C;                               // 0x08C
    bool b8D;                               // 0x08D
    InlineString16 aStrings[5];             // 0x090
    int n158;                               // 0x158
    void* p160;                             // 0x160

    Object_14066E350();   // 0x000000014066E350
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    __forceinline String_140035890() { sub_000000014005CDA0(this, g_00000001415F6C40, 0); _ReadWriteBarrier(); /* non-original: only keeps the order of the stores after the call */ }
};
extern void* g_0000000141794DC8[];   // 0x0000000141794DC8

struct TreeHead_140CB8D70
{
    TreeHead_140CB8D70* pRoot;              // 0x00
    TreeHead_140CB8D70* pLeft;              // 0x08
    TreeHead_140CB8D70* pRight;             // 0x10
    bool bRed;                              // 0x18
    void* p20;                              // 0x20

    TreeHead_140CB8D70() : pRoot(nullptr), pLeft(this), pRight(this), bRed(false), p20(nullptr) {}
};

struct UIntHashTable_14008B260
{
    unsigned long long nBucketCount;        // +0x00
    void** ppBuckets;                       // +0x08
    unsigned long long nSize;               // +0x10
    float fMaxLoadFactor;                   // +0x18
    UIntHashTable_14008B260() { nBucketCount = 8; nSize = 0; ppBuckets = nullptr; fMaxLoadFactor = 1.0f; }

};

struct Tail_140CB8D70
{
    int n00;                                // 0x00
    char pad04[4];
    bool b08;                               // 0x08
    char pad09[9];
    bool b12;                               // 0x12
    Tail_140CB8D70() { n00 = 0; b08 = false; b12 = false; }
};

struct Middle_140CB8D70 : Object_14066E350
{
    __forceinline Middle_140CB8D70() { pVtbl = (const char*)g_0000000141794DC8; }
};

struct Object_140CB8D70 : Middle_140CB8D70
{
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    void* p198;                             // 0x198
    bool b1A0;                              // 0x1A0
    bool b1A1;                              // 0x1A1
#define INIT1A0 b1A0(false), b1A1(true)

    char pad1A2[0x3E];
    UIntHashTable_14008B260 tMap;           // 0x1E0
    char pad200[8];
    void* p208;                             // 0x208
    void* p210;                             // 0x210
    void* p218;                             // 0x218
    void* p220;                             // 0x220
    void* p228;                             // 0x228
    void* p230;                             // 0x230
    TreeHead_140CB8D70 tTree238;            // 0x238
    TreeHead_140CB8D70 tTree260;            // 0x260
    char pad288[2];
    bool b28A;                              // 0x28A
    int n28C;                               // 0x28C
    short n290;                             // 0x290
    bool b292;                              // 0x292
    void* p298;                             // 0x298
    short n2A0;                             // 0x2A0
    bool b2A2;                              // 0x2A2
    String_140035890 tName;                 // 0x2A8
    int n2D0;                               // 0x2D0
    char pad2D4[4];
    bool b2D8;                              // 0x2D8
    char pad2D9[9];
    bool b2E2;                              // 0x2E2
#define TAILINIT , n2D0(0), b2D8(false), b2E2(false)

    Object_140CB8D70();
};

// 0x0000000140CB8D70
Object_140CB8D70::Object_140CB8D70()
    : p168(nullptr), p170(nullptr), p178(nullptr), p180(nullptr), p188(nullptr), p190(nullptr), p198(nullptr), INIT1A0,
      p208(nullptr), p210(nullptr), p218(nullptr), p220(nullptr), p228(nullptr), p230(nullptr),
      b28A(false), n28C(0), n290(0), b292(true), p298(nullptr), n2A0(0), b2A2(false) TAILINIT
{
}
