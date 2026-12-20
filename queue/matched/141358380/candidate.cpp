#include <locale>

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Allocate_141358380 {};
// non-original stand-in for the game's allocating operator new (it returns null when the allocator fails).
inline void* operator new(unsigned long long nSize, Allocate_141358380) noexcept
{
    return GetAllocator()->Allocate(nSize, 0x10);
}

extern const char g_00000001417FAA40[];   // 0x00000001417FAA40

// The stream buffer's state, laid out as MSVC's basic_streambuf<char>.
struct StreamBuf_141358380
{
    const void* pVtbl;                  // 0x00
    char* _Gfirst;                      // 0x08
    char* _Pfirst;                      // 0x10
    char** _IGfirst;                    // 0x18
    char** _IPfirst;                    // 0x20
    char* _Gnext;                       // 0x28
    char* _Pnext;                       // 0x30
    char** _IGnext;                     // 0x38
    char** _IPnext;                     // 0x40
    int _Gcount;                        // 0x48
    int _Pcount;                        // 0x4C
    int* _IGcount;                      // 0x50
    int* _IPcount;                      // 0x58
    std::locale* _Plocale;              // 0x60

    StreamBuf_141358380();

    void setp(char* pFirst, char* pLast)
    {
        *_IPfirst = pFirst;
        *_IPnext = pFirst;
        *_IPcount = static_cast<int>(pLast - pFirst);
    }
    void setg(char* pFirst, char* pNext, char* pLast)
    {
        *_IGfirst = pFirst;
        *_IGnext = pNext;
        *_IGcount = static_cast<int>(pLast - pNext);
    }
    void _Init()
    {
        _IGfirst = &_Gfirst;
        _IPfirst = &_Pfirst;
        _IGnext = &_Gnext;
        _IPnext = &_Pnext;
        _IGcount = &_Gcount;
        _IPcount = &_Pcount;
        setp(nullptr, nullptr);
        setg(nullptr, nullptr, nullptr);
    }
};

// 0x0000000141358380
StreamBuf_141358380::StreamBuf_141358380()
    : pVtbl(g_00000001417FAA40),
      _Plocale(new (Allocate_141358380{}) std::locale)
{
    _Init();
}
