struct alignas(16) AlignedMatrix_140FE07F0
{
    float a[16];
};
struct Matrix_140FE07F0
{
    float a[16];
};
extern const AlignedMatrix_140FE07F0 g_0000000141FA2680;   // 0x0000000141FA2680
// iblis: differs only the identity matrix the default store opens with is read here, 16 bytes at a time
extern void* const g_00000001416CF070[];   // 0x00000001416CF070
extern void* const g_00000001416CEE30[];   // 0x00000001416CEE30

struct Object_140FE0510
{
    char aUnknown00[0x1F0];

    Object_140FE0510();   // 0x0000000140FE0510
};

struct Shared_00000001405A5060;
struct View_140FE0DB0;
void sub_0000000140FE0DB0(View_140FE0DB0* pThis, Shared_00000001405A5060** ppSource);   // 0x0000000140FE0DB0

struct Vector3_140FE07F0
{
    float x;
    float y;
    float z;
};

struct Root_140FE07F0
{
    void* const* pVtbl;                     // 0x00

    Root_140FE07F0() {}
};

struct Base_140FE07F0 : Root_140FE07F0
{
    long volatile nRefs;                    // 0x08
    long volatile nWeakRefs;                // 0x0C
    unsigned long long nFlags;              // 0x10
    float fScale;                           // 0x18
    Matrix_140FE07F0 tTransform;            // 0x1C

    Base_140FE07F0()
        : nRefs(0), nWeakRefs(0), nFlags(6), fScale(1.0f)
    {
        *(void* const* volatile*)&pVtbl = g_00000001416CF070;
        tTransform = (const Matrix_140FE07F0&)g_0000000141FA2680;
    }
};

struct Middle_140FE07F0 : Base_140FE07F0
{
    Middle_140FE07F0() { pVtbl = g_00000001416CEE30; }
};

struct View_140FE07F0 : Middle_140FE07F0
{
    Vector3_140FE07F0 tOrigin;              // 0x60
    int nWidth;                             // 0x6C
    Shared_00000001405A5060* pSource;       // 0x70
    long volatile nHeight;                  // 0x78
    int nDepth;                             // 0x7C
    void* p80;                              // 0x80
    Object_140FE0510 tState;                // 0x88
    void* p278;                             // 0x278
    void* p280;                             // 0x280
    void* p288;                             // 0x288
    void* p290;                             // 0x290
    void* p298;                             // 0x298
    int n2A0;                               // 0x2A0

    View_140FE07F0(Shared_00000001405A5060** ppSource, const Vector3_140FE07F0& tAt, int nW, int nH, int nD);
};

// The constructor of a view: identity transform, place and size as given, then the source it shows.
// non-original: the first vtable store and the counts are volatile to keep the order of their stores.
// 0x0000000140FE07F0
View_140FE07F0::View_140FE07F0(Shared_00000001405A5060** ppSource, const Vector3_140FE07F0& tAt, int nW, int nH, int nD)
    : tOrigin(tAt), nWidth(nW), pSource(nullptr), nHeight(nH), nDepth(nD), p80(nullptr),
      p278(nullptr), p280(nullptr), p288(nullptr), p290(nullptr), p298(nullptr), n2A0(0)
{
    sub_0000000140FE0DB0((View_140FE0DB0*)this, ppSource);
}
