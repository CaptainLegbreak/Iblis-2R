// The constructor of the statically linked string output stream (std::basic_ostringstream<char>), with the virtual base
// built in place: written with explicit tables because the classes' own tables are not named yet.
extern "C" void _ReadWriteBarrier();
extern "C" void _ReadBarrier();
extern "C" void _WriteBarrier();
#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_WriteBarrier)
#pragma intrinsic(_ReadWriteBarrier)

extern int g_00000001417FAC48[];    // 0x00000001417FAC48
extern void* g_00000001417FAA30[];   // 0x00000001417FAA30
extern const char g_00000001417FAC20[];   // 0x00000001417FAC20
extern const char g_00000001417FAA38[];   // 0x00000001417FAA38
extern const char g_00000001417FAAB8[];   // 0x00000001417FAAB8

struct StreamBuf_141358380
{
    const void* pVtbl;              // 0x00
    char aUnk08[0x60];

    StreamBuf_141358380();   // 0x0000000141358380
};

struct StringBuf_1413570C0 : StreamBuf_141358380
{
    char* pSeekHigh;                // 0x68
    int nState;                     // 0x70
};

struct Ios_1413570C0
{
    const void* pVtbl;              // 0x00
    unsigned long long nState;      // 0x08
    char aUnk10[0x20];
    void* p30;                      // 0x30
    void* p38;                      // 0x38
    void* p40;                      // 0x40

    void Init(StreamBuf_141358380* pBuffer);   // 0x0000000141358450
};

struct OStringStream_1413570C0
{
    const int* pVbtbl;              // 0x00
    char aBuffer[0x78];             // 0x08
    int n80;
    int nVtorDisp;                  // 0x84
    Ios_1413570C0 tIos;             // 0x88

    __forceinline Ios_1413570C0* Ios() { return (Ios_1413570C0*)((char*)this + pVbtbl[1]); }
    __forceinline void SetIos(const void* pVtbl, int nSize)
    {
        *(const void**)((char*)this + pVbtbl[1]) = pVtbl;
        int nDisp = pVbtbl[1];
        *(int*)((char*)this + nDisp - 4) = nDisp - nSize;
    }

    OStringStream_1413570C0* Construct();
};

// 0x00000001413570C0
OStringStream_1413570C0* OStringStream_1413570C0::Construct()
{
    _ReadWriteBarrier();
    pVbtbl = g_00000001417FAC48;
    _ReadWriteBarrier();
    tIos.nState = 0;
    _ReadWriteBarrier();
    tIos.pVtbl = g_00000001417FAA30;
    tIos.p30 = nullptr;
    tIos.p38 = nullptr;
    tIos.p40 = nullptr;
    _ReadWriteBarrier();   // non-original: the base constructor reads the table through the object again
    SetIos(g_00000001417FAC20, 0x10);
    Ios()->Init((StreamBuf_141358380*)aBuffer);
    SetIos(g_00000001417FAA38, 0x88);
    StringBuf_1413570C0* pBuffer = (StringBuf_1413570C0*)aBuffer;
    pBuffer->StreamBuf_141358380::StreamBuf_141358380();
    pBuffer->pVtbl = g_00000001417FAAB8;
    pBuffer->pSeekHigh = nullptr;
    pBuffer->nState = 4;
    return this;
}
