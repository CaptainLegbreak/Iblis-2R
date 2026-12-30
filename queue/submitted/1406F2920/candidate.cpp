inline void* operator new(unsigned long long, void* p) { return p; }

// What a member of a reflected struct is: its name, where it is and which kind.
struct Field_1406F2920
{
    const char* pName;                      // 0x00
    int nOffset;                            // 0x08
    int nOffsetHigh;                        // 0x0C  or how many there are
    int nType;                              // 0x10
    int nFlags;                             // 0x14

    Field_1406F2920(const char* p, int nAt, int nKind)
    {
        pName = p;
        nOffset = nAt;
        nType = nKind;
        nOffsetHigh = 0;
        nFlags = 0;
    }
    Field_1406F2920(const char* p, int nAt, int nCount, int nKind, int n)
    {
        pName = p;
        nOffset = nAt;
        nOffsetHigh = nCount;
        nFlags = n;
        nType = nKind;
    }
};
struct Type_1406F2920
{
    const char* pName;                      // 0x00
    const Field_1406F2920* pFields;         // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void (*pInit)(char* pItem);             // 0x18
};
struct Registered_1406F2920 { char n; };

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler puts the whole table in the image data, where the original fills it on the first call.
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern int g_0000000141F777D0;   // 0x0000000141F777D0
extern Field_1406F2920 g_0000000141F77410[40];   // 0x0000000141F77410
extern Type_1406F2920 g_0000000141CF1F70;   // 0x0000000141CF1F70
extern Registered_1406F2920 g_0000000141D3A4CA;   // 0x0000000141D3A4CA
void sub_00000001406F2910(char* pItem);   // 0x00000001406F2910
template<class T, int N> inline int CountOf(T (&)[N]) { return N; }

// Tells the reflection what a body is made of.
// 0x00000001406F2920
Registered_1406F2920* sub_00000001406F2920()
{
    if (g_0000000141F777D0 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F777D0);
        if (g_0000000141F777D0 == -1)
        {
            new (&g_0000000141F77410[0]) Field_1406F2920("index", 0, 4);
            new (&g_0000000141F77410[1]) Field_1406F2920("transform", 16, 13);
            new (&g_0000000141F77410[2]) Field_1406F2920("linearVelocity", 48, 10);
            new (&g_0000000141F77410[3]) Field_1406F2920("angularVelocity", 64, 10);
            new (&g_0000000141F77410[4]) Field_1406F2920("sweep", 80, 15);
            new (&g_0000000141F77410[5]) Field_1406F2920("I", 176, 14);
            new (&g_0000000141F77410[6]) Field_1406F2920("invI", 240, 14);
            new (&g_0000000141F77410[7]) Field_1406F2920("force", 304, 10);
            new (&g_0000000141F77410[8]) Field_1406F2920("torque", 320, 10);
            new (&g_0000000141F77410[9]) Field_1406F2920("fixtureList", 344, 4);
            new (&g_0000000141F77410[10]) Field_1406F2920("fixtureCount", 348, 4);
            new (&g_0000000141F77410[11]) Field_1406F2920("jointListKey", 352, 4);
            new (&g_0000000141F77410[12]) Field_1406F2920("mass", 356, 9);
            new (&g_0000000141F77410[13]) Field_1406F2920("invMass", 360, 9);
            new (&g_0000000141F77410[14]) Field_1406F2920("gravityScale", 364, 9);
            new (&g_0000000141F77410[15]) Field_1406F2920("linearDamping", 368, 9);
            new (&g_0000000141F77410[16]) Field_1406F2920("angularDamping", 372, 9);
            new (&g_0000000141F77410[17]) Field_1406F2920("inertiaScale", 376, 9);
            new (&g_0000000141F77410[18]) Field_1406F2920("sleepTime", 380, 9);
            new (&g_0000000141F77410[19]) Field_1406F2920("minRadius", 384, 9);
            new (&g_0000000141F77410[20]) Field_1406F2920("maxRadius", 388, 9);
            new (&g_0000000141F77410[21]) Field_1406F2920("approximateRadius", 392, 9);
            new (&g_0000000141F77410[22]) Field_1406F2920("massStabilizationScale", 396, 9);
            new (&g_0000000141F77410[23]) Field_1406F2920("islandStamp", 400, 7);
            new (&g_0000000141F77410[24]) Field_1406F2920("awakeIndex", 404, 4);
            new (&g_0000000141F77410[25]) Field_1406F2920("revision", 408, 6);
            new (&g_0000000141F77410[26]) Field_1406F2920("toiCount", 410, 5);
            new (&g_0000000141F77410[27]) Field_1406F2920("debugBin", 411, 5);
            new (&g_0000000141F77410[28]) Field_1406F2920("name", 412, 16, 12, 0);
            new (&g_0000000141F77410[29]) Field_1406F2920("bodyType", 428, 2);
            new (&g_0000000141F77410[30]) Field_1406F2920("enableSleeping", 429, 1);
            new (&g_0000000141F77410[31]) Field_1406F2920("isAwake", 430, 1);
            new (&g_0000000141F77410[32]) Field_1406F2920("isEnabled", 431, 1);
            new (&g_0000000141F77410[33]) Field_1406F2920("isStabilized", 432, 1);
            new (&g_0000000141F77410[34]) Field_1406F2920("useContinuous", 433, 1);
            new (&g_0000000141F77410[35]) Field_1406F2920("isBullet", 434, 1);
            new (&g_0000000141F77410[36]) Field_1406F2920("isSubset", 435, 1);
            new (&g_0000000141F77410[37]) Field_1406F2920("isFast", 436, 1);
            new (&g_0000000141F77410[38]) Field_1406F2920("allowFastRotation", 437, 1);
            new (&g_0000000141F77410[39]) Field_1406F2920("characterMover", 438, 1);
            crt::_Init_thread_footer(&g_0000000141F777D0);
        }
    }
    Type_1406F2920* const pType = &g_0000000141CF1F70;
    pType->pInit = sub_00000001406F2910;
    pType->nFields = CountOf(g_0000000141F77410);
    pType->pFields = g_0000000141F77410;
    pType->nSize = 448;
    pType->pName = "dmBody";
    return &g_0000000141D3A4CA;
}
