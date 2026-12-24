// 0x0000000140C478D0  constructor: runs the base constructor with its two arguments, installs the vtable,
// clears the members and sets up an empty short string at +0x1A8

extern void* g_00000001416A8970[];   // 0x00000001416A8970

struct sub_0000000140C478D0_Base
{
    void** pVtbl;                                // +0x000
    char _unk0x008[0x160];

    sub_0000000140C478D0_Base(void* pArg1, void* pArg2);   // 0x00000001405FEA10
};

struct sub_0000000140C478D0_String
{
    char* pData;                     // +0x00
    unsigned long long nSize;        // +0x08
    unsigned long long nCapacity;    // +0x10
    char szBuffer[16];               // +0x18

    sub_0000000140C478D0_String()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct sub_0000000140C478D0_Pair
{
    void* pFirst;
    void* pSecond;
};

struct sub_0000000140C478D0_Object : sub_0000000140C478D0_Base
{
    void* pUnk0x168;                             // +0x168
    void* pUnk0x170;                             // +0x170
    void* pUnk0x178;                             // +0x178
    void* pUnk0x180;                             // +0x180
    void* pUnk0x188;                             // +0x188
    void* pUnk0x190;                             // +0x190
    void* pUnk0x198;                             // +0x198
    unsigned short wFlags;                       // +0x1A0
    sub_0000000140C478D0_String sName;           // +0x1A8
    sub_0000000140C478D0_Pair pair;              // +0x1D0
    bool bUnk0x1E0;                              // +0x1E0

    sub_0000000140C478D0_Object(void* pArg1, void* pArg2);
};

// 0x0000000140C478D0
sub_0000000140C478D0_Object::sub_0000000140C478D0_Object(void* pArg1, void* pArg2)
    : sub_0000000140C478D0_Base(pArg1, pArg2), pUnk0x188(0), pUnk0x190(0), pUnk0x198(0), wFlags(0x100), pair(), bUnk0x1E0(false)
{
    pVtbl = g_00000001416A8970;
    pUnk0x168 = 0;
    pUnk0x170 = 0;
    pUnk0x178 = 0;
    pUnk0x180 = 0;
}
