inline void* operator new(unsigned long long, void* p) { return p; }

// What a member of a reflected struct is: its name, where it is and which kind.
struct Field_1406F6160
{
    const char* pName;                      // 0x00
    int nOffset;                            // 0x08
    int nOffsetHigh;                        // 0x0C
    int nType;                              // 0x10
    int nFlags;                             // 0x14

    Field_1406F6160(const char* p, int nAt, int nKind)
    {
        pName = p;
        nOffset = nAt;
        nType = nKind;
        nOffsetHigh = 0;
        nFlags = 0;
    }
};
struct Type_1406F6160
{
    const char* pName;                      // 0x00
    const Field_1406F6160* pFields;         // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void (*pInit)(void* pItem);             // 0x18
};
struct Registered_1406F6160 { char n; };

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: the compiler puts the whole table in the image data, where the original fills it on the first call.
extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern int g_0000000141F778C8;   // 0x0000000141F778C8
extern Field_1406F6160 g_0000000141F778D0[35];   // 0x0000000141F778D0
extern Type_1406F6160 g_0000000141CF1FF0;   // 0x0000000141CF1FF0
extern Registered_1406F6160 g_0000000141D3A4CD;   // 0x0000000141D3A4CD
void sub_00000001406F6140(void* pItem);   // 0x00000001406F6140
template<class T, int N> inline int CountOf(T (&)[N]) { return N; }

// Tells the reflection what a fixture is made of.
// 0x00000001406F6160
Registered_1406F6160* sub_00000001406F6160()
{
    if (g_0000000141F778C8 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F778C8);
        if (g_0000000141F778C8 == -1)
        {
            new (&g_0000000141F778D0[0]) Field_1406F6160("aabb", 0, 11);
            new (&g_0000000141F778D0[1]) Field_1406F6160("type", 32, 2);
            new (&g_0000000141F778D0[2]) Field_1406F6160("shapeIndex", 36, 4);
            new (&g_0000000141F778D0[3]) Field_1406F6160("userData", 40, 23);
            new (&g_0000000141F778D0[4]) Field_1406F6160("contactListKey", 48, 4);
            new (&g_0000000141F778D0[5]) Field_1406F6160("contactCount", 52, 4);
            new (&g_0000000141F778D0[6]) Field_1406F6160("ownerIndex", 56, 4);
            new (&g_0000000141F778D0[7]) Field_1406F6160("ownerNext", 60, 4);
            new (&g_0000000141F778D0[8]) Field_1406F6160("density", 64, 9);
            new (&g_0000000141F778D0[9]) Field_1406F6160("minRadius", 68, 9);
            new (&g_0000000141F778D0[10]) Field_1406F6160("maxRadius", 72, 9);
            new (&g_0000000141F778D0[11]) Field_1406F6160("friction", 76, 9);
            new (&g_0000000141F778D0[12]) Field_1406F6160("restitution", 80, 9);
            new (&g_0000000141F778D0[13]) Field_1406F6160("rollingResistance", 84, 9);
            new (&g_0000000141F778D0[14]) Field_1406F6160("impulseFactor", 88, 9);
            new (&g_0000000141F778D0[15]) Field_1406F6160("explosionFactor", 92, 9);
            new (&g_0000000141F778D0[16]) Field_1406F6160("explosionLiftFactor", 96, 9);
            new (&g_0000000141F778D0[17]) Field_1406F6160("windFactor", 100, 9);
            new (&g_0000000141F778D0[18]) Field_1406F6160("dragFactor", 104, 9);
            new (&g_0000000141F778D0[19]) Field_1406F6160("liftFactor", 108, 9);
            new (&g_0000000141F778D0[20]) Field_1406F6160("aabbMargin", 112, 9);
            new (&g_0000000141F778D0[21]) Field_1406F6160("characterPush", 116, 9);
            new (&g_0000000141F778D0[22]) Field_1406F6160("softContactFrequencyHz", 120, 9);
            new (&g_0000000141F778D0[23]) Field_1406F6160("softContactDampingRatio", 124, 9);
            new (&g_0000000141F778D0[24]) Field_1406F6160("filter", 128, 22);
            new (&g_0000000141F778D0[25]) Field_1406F6160("index", 136, 4);
            new (&g_0000000141F778D0[26]) Field_1406F6160("proxyId", 140, 4);
            new (&g_0000000141F778D0[27]) Field_1406F6160("revision", 144, 6);
            new (&g_0000000141F778D0[28]) Field_1406F6160("materialId", 146, 6);
            new (&g_0000000141F778D0[29]) Field_1406F6160("gameFlags", 148, 6);
            new (&g_0000000141F778D0[30]) Field_1406F6160("boneIndex", 150, 3);
            new (&g_0000000141F778D0[31]) Field_1406F6160("ownerType", 152, 2);
            new (&g_0000000141F778D0[32]) Field_1406F6160("isSensor", 153, 1);
            new (&g_0000000141F778D0[33]) Field_1406F6160("useContinuous", 154, 1);
            new (&g_0000000141F778D0[34]) Field_1406F6160("clientDebugDraw", 155, 1);
            crt::_Init_thread_footer(&g_0000000141F778C8);
        }
    }
    Type_1406F6160* const pType = &g_0000000141CF1FF0;
    pType->pInit = sub_00000001406F6140;
    pType->nFields = CountOf(g_0000000141F778D0);
    pType->pFields = g_0000000141F778D0;
    pType->nSize = 160;
    pType->pName = "dmFixture";
    return &g_0000000141D3A4CD;
}
