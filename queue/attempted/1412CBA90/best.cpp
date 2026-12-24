// The constructor of the statically linked string output stream (std::basic_ostringstream<char>), with the virtual base
// built in place: written with explicit tables because the classes' own tables are not named yet.
extern "C" void _ReadWriteBarrier();
extern "C" void _ReadBarrier();
extern "C" void _WriteBarrier();
#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_WriteBarrier)
#pragma intrinsic(_ReadWriteBarrier)

extern int g_000000014170CD68[];    // 0x000000014170CD68
extern void* g_000000014170CC90[];   // 0x000000014170CC90
extern const char g_000000014170CE40[];   // 0x000000014170CE40
extern const char g_000000014170D078[];   // 0x000000014170D078
extern const char g_000000014170CCD0[];   // 0x000000014170CCD0

struct StreamBuf_1412CD030
{
    const void* pVtbl;              // 0x00
    char aUnk08[0x60];

    StreamBuf_1412CD030();   // 0x00000001412CD030
};

struct StringBuf_1412CBA90 : StreamBuf_1412CD030
{
    char* pSeekHigh;                // 0x68
    int nState;                     // 0x70
};

struct Ios_1412CBA90
{
    const void* pVtbl;              // 0x00
    unsigned long long nState;      // 0x08
    char aUnk10[0x20];
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40

    void Init(StreamBuf_1412CD030* pBuffer);   // 0x00000001412CD100
};

struct OStringStream_1412CBA90
{
    const int* pVbtbl;              // 0x00
    char aBuffer[0x78];             // 0x08
    int n80;
    int nVtorDisp;                  // 0x84
    Ios_1412CBA90 tIos;             // 0x88

    __forceinline Ios_1412CBA90* Ios() { return (Ios_1412CBA90*)((char*)this + pVbtbl[1]); }
    __forceinline void SetIos(const void* pVtbl, int nSize)
    {
        *(const void**)((char*)this + pVbtbl[1]) = pVtbl;
        int nDisp = pVbtbl[1];
        *(int*)((char*)this + nDisp - 4) = nDisp - nSize;
    }

    OStringStream_1412CBA90* Construct();
};

// 0x00000001412CBA90
OStringStream_1412CBA90* OStringStream_1412CBA90::Construct()
{
    _ReadWriteBarrier();
    pVbtbl = g_000000014170CD68;
    _ReadWriteBarrier();
    tIos.nState = 0;
    _ReadWriteBarrier();
    tIos.pVtbl = g_000000014170CC90;
    tIos.p30 = nullptr;
    tIos.p38 = nullptr;
    tIos.p40 = nullptr;
    _ReadWriteBarrier();   // non-original: the base constructor reads the table through the object again
    SetIos(g_000000014170CE40, 0x10);
    Ios()->Init((StreamBuf_1412CD030*)aBuffer);
    SetIos(g_000000014170D078, 0x88);
    StringBuf_1412CBA90* pBuffer = (StringBuf_1412CBA90*)aBuffer;
    pBuffer->StreamBuf_1412CD030::StreamBuf_1412CD030();
    pBuffer->pVtbl = g_000000014170CCD0;
    pBuffer->pSeekHigh = nullptr;
    pBuffer->nState = 4;
    return this;
}
