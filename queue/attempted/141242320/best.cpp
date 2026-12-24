extern void* g_0000000141709228[];   // 0x0000000141709228
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162BFD0[];   // 0x000000014162BFD0

// Storage of 0x28 bytes for a type-erased callable: the object itself, or a heap pointer with the low bit set.
struct Storage_14006E5A0
{
    unsigned long long aWords[5];
};
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
String_1400357E0* sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Timestamp_140127C40
{
    unsigned long long nNanoseconds;
};
Timestamp_140127C40 sub_0000000140127C40();   // 0x0000000140127C40

// A one-pointer callable kept in a storage: base vtable, captured value, derived vtable.
struct Callable_141242320
{
    void** pVtbl;
    void* pCapture;
};

struct Desc_141242320
{
    bool b0;                        // 0x00
    Storage_14006E5A0 tCallback1;   // 0x08
    Storage_14006E5A0 tCallback2;   // 0x30
    String_1400357E0 tText1;        // 0x58
    String_1400357E0 tText2;        // 0x80
    String_1400357E0 tText3;        // 0xA8
    String_1400357E0 tText4;        // 0xD0
    String_1400357E0 tText5;        // 0xF8
    bool b120;                      // 0x120
    unsigned long long n128;        // 0x128
    unsigned long long n130;        // 0x130
};

struct Object_141242320
{
    void** pVtbl;                   // 0x000
    bool b8;                        // 0x008
    Storage_14006E5A0 tCallback1;   // 0x010
    Storage_14006E5A0 tCallback2;   // 0x038
    String_1400357E0 tText1;        // 0x060
    String_1400357E0 tText2;        // 0x088
    String_1400357E0 tText3;        // 0x0B0
    String_1400357E0 tText4;        // 0x0D8
    String_1400357E0 tText5;        // 0x100
    bool b128;                      // 0x128
    unsigned long long n130;        // 0x130
    unsigned long long n138;        // 0x138
    int n140;                       // 0x140
    int n144;                       // 0x144 (not set)
    int n148;                       // 0x148
    short n14C;                     // 0x14C
    int n150;                       // 0x150
    void* p158;                     // 0x158
    int n160;                       // 0x160
    void* p168;   // 0x168
    void* p170;   // 0x170
    void* p178;   // 0x178
    void* p180;   // 0x180
    void* p188;   // 0x188
    void* p190;   // 0x190
    void* p198;   // 0x198
    void* p1A0;   // 0x1A0
    void* p1A8;   // 0x1A8
    void* p1B0;   // 0x1B0
    void* p1B8;   // 0x1B8
    void* p1C0;   // 0x1C0
    void* p1C8;   // 0x1C8
    void* p1D0;   // 0x1D0
    Storage_14006E5A0 tCallback3;   // 0x1D8
    String_1400357E0 tText6;        // 0x200
    Storage_14006E5A0 tClock;       // 0x228
    unsigned long long n250;        // 0x250
    unsigned long long n258;        // 0x258
    bool b260;                      // 0x260
    void* p268;                     // 0x268
    void* p270;                     // 0x270
    void* p278;                     // 0x278

    Object_141242320(const Desc_141242320& tDesc);
};

// Builds the object from its description: copies the two callbacks and five strings, sets defaults, an empty
// string and a callback that reads the clock (0x140127C40).
// 0x0000000141242320
Object_141242320::Object_141242320(const Desc_141242320& tDesc)
{
    pVtbl = g_0000000141709228;
    b8 = tDesc.b0;
    tCallback1.aWords[0] = 1;
    sub_000000014006E5A0(&tCallback1, (Storage_14006E5A0*)&tDesc.tCallback1);
    tCallback2.aWords[0] = 1;
    sub_000000014006E5A0(&tCallback2, (Storage_14006E5A0*)&tDesc.tCallback2);
    sub_000000014005CDB0(&tText1, tDesc.tText1.pData, tDesc.tText1.nSize);
    sub_000000014005CDB0(&tText2, tDesc.tText2.pData, tDesc.tText2.nSize);
    sub_000000014005CDB0(&tText3, tDesc.tText3.pData, tDesc.tText3.nSize);
    sub_000000014005CDB0(&tText4, tDesc.tText4.pData, tDesc.tText4.nSize);
    sub_000000014005CDB0(&tText5, tDesc.tText5.pData, tDesc.tText5.nSize);
    b128 = tDesc.b120;
    n130 = tDesc.n128;
    n138 = tDesc.n130;
    n140 = 3;
    n148 = 1;
    n14C = 1;
    n150 = 0;
    p158 = 0;
    n160 = 0;
    p168 = 0;
    p170 = 0;
    p178 = 0;
    p180 = 0;
    p188 = 0;
    p190 = 0;
    p198 = 0;
    p1A0 = 0;
    p1A8 = 0;
    p1B0 = 0;
    p1B8 = 0;
    p1C0 = 0;
    p1C8 = 0;
    p1D0 = 0;
    tCallback3.aWords[1] = 0;
    tCallback3.aWords[2] = 0;
    tCallback3.aWords[3] = 0;
    tCallback3.aWords[4] = 0;
    tCallback3.aWords[0] = 1;
    tText6.nSize = 0;
    tText6.pData = tText6.aBuffer;
    tText6.nCapacity = 0x800000000000000F;
    tText6.pData[0] = 0;
    Callable_141242320* pClock = (Callable_141242320*)&tClock;
    pClock->pVtbl = g_000000014162B7F8;
    pClock->pCapture = (void*)&sub_0000000140127C40;
    pClock->pVtbl = g_000000014162BFD0;
    n250 = tDesc.n128;
    n258 = tDesc.n130;
    b260 = false;
    p268 = 0;
    p270 = 0;
    p278 = 0;
}
