// iblis: std:c++17
#include <string>

void* sub_00000001407C3B00(unsigned long long nBytes);   // 0x00000001407C3B00
[[noreturn]] void sub_0000000141547364();   // 0x0000000141547364
struct StreamBuf_141358380;
extern const int g_00000001417FAC28[];   // 0x00000001417FAC28
extern const char g_00000001417FAA30[];   // 0x00000001417FAA30
extern const char g_00000001417FABE0[];   // 0x00000001417FABE0
extern const char g_00000001417FAC18[];   // 0x00000001417FAC18
extern const char g_00000001417FAAB8[];   // 0x00000001417FAAB8

// The stream buffer's state, laid out as MSVC's basic_streambuf<char>.
struct StreamBuf_141358380
{
    const void* pVtbl;                      // 0x00
    char* _Gfirst;                          // 0x08
    char* _Pfirst;                          // 0x10
    char** _IGfirst;                        // 0x18
    char** _IPfirst;                        // 0x20
    char* _Gnext;                           // 0x28
    char* _Pnext;                           // 0x30
    char** _IGnext;                         // 0x38
    char** _IPnext;                         // 0x40
    int _Gcount;                            // 0x48
    int _Pcount;                            // 0x4C
    int* _IGcount;                          // 0x50
    int* _IPcount;                          // 0x58
    void* _Plocale;                         // 0x60

    StreamBuf_141358380();   // 0x0000000141358380

    __forceinline void setg(char* pFirst, char* pNext, char* pLast)
    {
        *_IGfirst = pFirst;
        *_IGnext = pNext;
        *_IGcount = static_cast<int>(pLast - pNext);
    }
};
// std::stringbuf.
struct StringBuf : StreamBuf_141358380
{
    enum { _Allocated = 1, _Constant = 2, _Noread = 4 };
    char* _Seekhigh;                        // 0x68
    int _Mystate;                           // 0x70

    __forceinline StringBuf(const std::string& tText, int nState)
    {
        pVtbl = g_00000001417FAAB8;
        _Init(tText.c_str(), tText.size(), nState);
    }
    __forceinline void _Init(const char* pText, unsigned long long nCount, int nState)
    {
        if (nCount > 0x7FFFFFFF)
            sub_0000000141547364();
        if (nCount != 0)
        {
            char* const pNew = static_cast<char*>(sub_00000001407C3B00(nCount));
            memcpy(pNew, pText, nCount);
            _Seekhigh = pNew + nCount;
            setg(pNew, pNew, _Seekhigh);
            nState |= _Allocated;
        }
        else
            _Seekhigh = nullptr;
        _Mystate = nState;
    }
};
// std::ios, the base that the streams share.
struct Ios_141358450
{
    const void* pVtbl;                      // 0x00
    unsigned long long _Stdstr;             // 0x08
    char a10[0x20];                         // 0x10
    void* _Ploc;                            // 0x30
    void* _Mystrbuf;                        // 0x38
    void* _Tiestr;                          // 0x40

    void sub_0000000141358450(StreamBuf_141358380* pBuffer);   // 0x0000000141358450
};
// What std::istringstream has before its buffer. Its constructor does what those of the stream classes do up to the buffer's.
struct StreamHead
{
    const int* pVbtable;                    // 0x00
    long long _Chcount;                     // 0x08

    __forceinline Ios_141358450* Base() { return reinterpret_cast<Ios_141358450*>(reinterpret_cast<char*>(this) + pVbtable[1]); }
    __forceinline void SetBase(const void* pTheVtbl, int nOwnSize)
    {
        Base()->pVtbl = pTheVtbl;
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + pVbtable[1] - 4) = pVbtable[1] - nOwnSize;
    }
    __forceinline StreamHead(Ios_141358450* pIos, StreamBuf_141358380* pBuffer)
    {
        pVbtable = g_00000001417FAC28;
        pIos->_Stdstr = 0;
        pIos->pVtbl = g_00000001417FAA30;
        pIos->_Ploc = nullptr;
        pIos->_Mystrbuf = nullptr;
        pIos->_Tiestr = nullptr;
        SetBase(g_00000001417FABE0, 0x18);
        _Chcount = 0;
        Base()->sub_0000000141358450(pBuffer);
        SetBase(g_00000001417FAC18, 0x90);
    }
};
// std::istringstream as the toolset lays it out: the constructors of its bases are inlined here, so they are written out.
struct StringStream_141357920 : StreamHead
{
    StringBuf _Stringbuffer;                // 0x10
    int nPad;                               // 0x88
    int nVtorDisp;                          // 0x8C
    Ios_141358450 tIos;                     // 0x90

    StringStream_141357920(const std::string& tText);
};

// 0x0000000141357920
StringStream_141357920::StringStream_141357920(const std::string& tText)
    : StreamHead(&tIos, &_Stringbuffer), _Stringbuffer(tText, StringBuf::_Constant)
{
}
