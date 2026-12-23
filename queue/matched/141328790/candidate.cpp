// iblis: std:c++17
#include <new>
// The library's input stream over a string: a stream with a virtual ios base over a buffer that reads a text.
struct View_140D3D990;
struct StringBuffer
{
    void* a00[10];                          // 0x00
    char aText[16];                         // 0x50
    int nMode;                              // 0x60

    StringBuffer(const View_140D3D990& tView, unsigned nNewMode);   // 0x0000000140D3D990
    ~StringBuffer();   // 0x00000001403265B0
};
struct IosBase
{
    IosBase() : pBuffer(nullptr), nState(0) {}
    ~IosBase() {}
    virtual void* DeletingDestructor(unsigned int nFlags);   // 0x0000000140322CB0

    void Init(StringBuffer* p) { pBuffer = p; nState = p == nullptr; }

    StringBuffer* pBuffer;                  // 0x08
    int nState;                             // 0x10
};
#pragma vtordisp(off)   // the image has no displacement field before the virtual base
struct InStream : virtual IosBase
{
    explicit InStream(StringBuffer* p) : nCount(0) { Init(p); }
    ~InStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x0000000140326B60

    long long nCount;                       // 0x08
};
extern const char g_00000001417C6D48[];   // 0x00000001417C6D48
struct __declspec(novtable) InStringStream : InStream
{
    // The stream's own vtable, which __declspec(novtable) leaves out here: the original stores it in the constructor only.
    __forceinline InStringStream(const View_140D3D990& tView) : InStream(&tBuffer), tBuffer(SetVtable(tView), 8) {}
    __forceinline const View_140D3D990& SetVtable(const View_140D3D990& tView)
    {
        *(const void**)static_cast<IosBase*>(this) = g_00000001417C6D48;
        return tView;
    }
    ~InStringStream() {}
    void* DeletingDestructor(unsigned int nFlags) override;   // 0x000000014115CA80

    StringBuffer tBuffer;                   // 0x10
};
// Room for a stream that is built and ended by hand.
struct StreamRoom
{
    alignas(8) char aRoom[sizeof(InStringStream)];

    __forceinline InStringStream* Open(const View_140D3D990& tView) { return new (aRoom) InStringStream(tView); }
    __forceinline void Close() { ((InStringStream*)aRoom)->~InStringStream(); }
};
struct Clock_14132F630;
Clock_14132F630* sub_000000014132F630(Clock_14132F630* pStream, unsigned long long* pTime);   // 0x000000014132F630

struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;
    unsigned int dwHighDateTime;
};
typedef void (*GetSystemTimeFn_141328790)(D2FileTimeStrc* pTime);
extern GetSystemTimeFn_141328790 g_0000000141D1CA40;   // 0x0000000141D1CA40

struct Session_141328790
{
    char unk0x00[0xAC];
    int nSeconds;                           // 0xAC
    int nB0;                                // 0xB0
    char unk0xB4[0x180 - 0xB4];
    unsigned long long nTime;               // 0x180
};
struct Setter_141328790
{
    void* p00;                              // 0x00
    Session_141328790* pSession;           // 0x08
};
inline long long Now_141328790()
{
    D2FileTimeStrc tFile;
    g_0000000141D1CA40(&tFile);
    union { D2FileTimeStrc t; long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    return (tValue.n - 116444736000000000ll) * 100;
}

// Sets a session's server time from its text, and when that was.
// 0x0000000141328790
void sub_0000000141328790(Setter_141328790* pSetter, const View_140D3D990* pText)
{
    StreamRoom tRoom;
    {
        unsigned long long nTime = 0;
        InStringStream* const pStream = tRoom.Open(*pText);
        sub_000000014132F630(reinterpret_cast<Clock_14132F630*>(pStream), &nTime);
        pStream->~InStringStream();
        pSetter->pSession->nTime = nTime;
    }
    pSetter->pSession->nB0 = -1;
    pSetter->pSession->nSeconds = (int)(Now_141328790() / 1000000000);
}
