// iblis: std:c++17
#include <string>

void* sub_0000000140752F30(unsigned long long nBytes);   // 0x0000000140752F30
[[noreturn]] void sub_00000001414B8D24();   // 0x00000001414B8D24
struct StreamBuf_1412CD030;
extern const int g_000000014170CD48[];   // 0x000000014170CD48
extern const char g_000000014170CC90[];   // 0x000000014170CC90
extern const char g_000000014170CC98[];   // 0x000000014170CC98
extern const char g_000000014170CE38[];   // 0x000000014170CE38
extern const char g_000000014170CCD0[];   // 0x000000014170CCD0

// The stream buffer's state, laid out as MSVC's basic_streambuf<char>.
struct StreamBuf_1412CD030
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

    StreamBuf_1412CD030();   // 0x00000001412CD030

    __forceinline void setg(char* pFirst, char* pNext, char* pLast)
    {
        *_IGfirst = pFirst;
        *_IGnext = pNext;
        *_IGcount = static_cast<int>(pLast - pNext);
    }
};
// std::stringbuf.
struct StringBuf : StreamBuf_1412CD030
{
    enum { _Allocated = 1, _Constant = 2, _Noread = 4 };
    char* _Seekhigh;                        // 0x68
    int _Mystate;                           // 0x70

    __forceinline StringBuf(const std::string& tText, int nState)
    {
        pVtbl = g_000000014170CCD0;
        _Init(tText.c_str(), tText.size(), nState);
    }
    __forceinline void _Init(const char* pText, unsigned long long nCount, int nState)
    {
        if (nCount > 0x7FFFFFFF)
            sub_00000001414B8D24();
        if (nCount != 0)
        {
            char* const pNew = static_cast<char*>(sub_0000000140752F30(nCount));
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
struct Ios_1412CD100
{
    const void* pVtbl;                      // 0x00
    unsigned long long _Stdstr;             // 0x08
    char a10[0x20];                         // 0x10
    void* _Ploc;                            // 0x30
    void* _Mystrbuf;                        // 0x38
    void* _Tiestr;                          // 0x40

    void sub_00000001412CD100(StreamBuf_1412CD030* pBuffer);   // 0x00000001412CD100
};
// What std::istringstream has before its buffer. Its constructor does what those of the stream classes do up to the buffer's.
struct StreamHead
{
    const int* pVbtable;                    // 0x00
    long long _Chcount;                     // 0x08

    __forceinline Ios_1412CD100* Base() { return reinterpret_cast<Ios_1412CD100*>(reinterpret_cast<char*>(this) + pVbtable[1]); }
    __forceinline void SetBase(const void* pTheVtbl, int nOwnSize)
    {
        Base()->pVtbl = pTheVtbl;
        *reinterpret_cast<int*>(reinterpret_cast<char*>(this) + pVbtable[1] - 4) = pVbtable[1] - nOwnSize;
    }
    __forceinline StreamHead(Ios_1412CD100* pIos, StreamBuf_1412CD030* pBuffer)
    {
        pVbtable = g_000000014170CD48;
        pIos->_Stdstr = 0;
        pIos->pVtbl = g_000000014170CC90;
        pIos->_Ploc = nullptr;
        pIos->_Mystrbuf = nullptr;
        pIos->_Tiestr = nullptr;
        SetBase(g_000000014170CC98, 0x18);
        _Chcount = 0;
        Base()->sub_00000001412CD100(pBuffer);
        SetBase(g_000000014170CE38, 0x90);
    }
};
// std::istringstream as the toolset lays it out: the constructors of its bases are inlined here, so they are written out.
struct StringStream_1412CC2F0 : StreamHead
{
    StringBuf _Stringbuffer;                // 0x10
    int nPad;                               // 0x88
    int nVtorDisp;                          // 0x8C
    Ios_1412CD100 tIos;                     // 0x90

    StringStream_1412CC2F0(const std::string& tText);
};

// 0x00000001412CC2F0
StringStream_1412CC2F0::StringStream_1412CC2F0(const std::string& tText)
    : StreamHead(&tIos, &_Stringbuffer), _Stringbuffer(tText, StringBuf::_Constant)
{
}
