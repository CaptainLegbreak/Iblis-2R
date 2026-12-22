struct alignas(16) AlignedMatrix_141064AC0
{
    float a[16];
};
struct Matrix_141064AC0
{
    float a[16];
};
extern const AlignedMatrix_141064AC0 g_0000000142091C90;   // 0x0000000142091C90
// iblis: differs only the identity matrix the default store opens with is read here, 16 bytes at a time
extern void* const g_00000001417BC650[];   // 0x00000001417BC650
extern void* const g_00000001417BC410[];   // 0x00000001417BC410

struct Object_1410647E0
{
    char aUnknown00[0x1F0];

    Object_1410647E0();   // 0x00000001410647E0
};

struct Shared_0000000140614050;
struct View_141065080;
void sub_0000000141065080(View_141065080* pThis, Shared_0000000140614050** ppSource);   // 0x0000000141065080

struct Vector3_141064AC0
{
    float x;
    float y;
    float z;
};

struct Root_141064AC0
{
    void* const* pVtbl;                     // 0x00

    Root_141064AC0() {}
};

struct Base_141064AC0 : Root_141064AC0
{
    long volatile nRefs;                    // 0x08
    long volatile nWeakRefs;                // 0x0C
    unsigned long long nFlags;              // 0x10
    float fScale;                           // 0x18
    Matrix_141064AC0 tTransform;            // 0x1C

    Base_141064AC0()
        : nRefs(0), nWeakRefs(0), nFlags(6), fScale(1.0f)
    {
        *(void* const* volatile*)&pVtbl = g_00000001417BC650;
        tTransform = (const Matrix_141064AC0&)g_0000000142091C90;
    }
};

struct Middle_141064AC0 : Base_141064AC0
{
    Middle_141064AC0() { pVtbl = g_00000001417BC410; }
};

struct View_141064AC0 : Middle_141064AC0
{
    Vector3_141064AC0 tOrigin;              // 0x60
    int nWidth;                             // 0x6C
    Shared_0000000140614050* pSource;       // 0x70
    long volatile nHeight;                  // 0x78
    int nDepth;                             // 0x7C
    void* p80;                              // 0x80
    Object_1410647E0 tState;                // 0x88
    void* p278;                             // 0x278
    void* p280;                             // 0x280
    void* p288;                             // 0x288
    void* p290;                             // 0x290
    void* p298;                             // 0x298
    int n2A0;                               // 0x2A0

    View_141064AC0(Shared_0000000140614050** ppSource, const Vector3_141064AC0& tAt, int nW, int nH, int nD);
};

// The constructor of a view: identity transform, place and size as given, then the source it shows.
// non-original: the first vtable store and the counts are volatile to keep the order of their stores.
// 0x0000000141064AC0
View_141064AC0::View_141064AC0(Shared_0000000140614050** ppSource, const Vector3_141064AC0& tAt, int nW, int nH, int nD)
    : tOrigin(tAt), nWidth(nW), pSource(nullptr), nHeight(nH), nDepth(nD), p80(nullptr),
      p278(nullptr), p280(nullptr), p288(nullptr), p290(nullptr), p298(nullptr), n2A0(0)
{
    sub_0000000141065080((View_141065080*)this, ppSource);
}
