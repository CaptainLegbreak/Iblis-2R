// iblis: std:c++17
#include <new>
#include <chrono>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern const char g_000000014169B820[];   // 0x000000014169B820
struct DefaultAllocator
{
    const void* pVtbl;
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator_415AEB00* g_pAllocator;   // 0x0000000141E3F510
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
    static void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
ProtoString_14132B2C0* GetEmptyString();   // 0x00000001406A3620
// iblis: differs the others declare it as string const&(), this function needs the members
struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;             // 0x00
    unsigned int dwHighDateTime;            // 0x04
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141C2D868;   // 0x0000000141C2D868
extern const char g_00000001417341E8[];   // 0x00000001417341E8
// iblis: differs the others declare it as void*[], this function needs the members
struct Message_14148EB70
{
    void SharedDtor();   // 0x000000014148EB70
};
struct Message_140BB7BF0;
void sub_0000000140BB7BF0(Message_140BB7BF0* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7BF0
struct Message_1412CD560;
void sub_00000001412CD560(Message_1412CD560* pThis, const ProtoString_14132B2C0* pValue);   // 0x00000001412CD560
// The time since 1970.
inline std::chrono::nanoseconds Now_1412CE8C0()
{
    D2FileTimeStrc tFile;
    g_0000000141C2D868(&tFile);
    union { D2FileTimeStrc t; long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    typedef std::chrono::duration<long long, std::ratio<1, 10000000>> Ticks;
    std::chrono::nanoseconds t = Ticks(tValue.n);
    t -= Ticks(116444736000000000ll);
    return t;
}
inline long long NowMilliseconds_1412CE8C0() { return std::chrono::duration_cast<std::chrono::milliseconds>(Now_1412CE8C0()).count(); }
struct Bits_1412CE8C0
{
    unsigned int aHasBits[1];               // 0x00
    int nCachedSize;                        // 0x04
};
struct Record_1412CE8C0
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tUnknownFields;        // 0x08
    Bits_1412CE8C0 tBits;                           // 0x30
    ProtoString_14132B2C0* p38;             // 0x38
    ProtoString_14132B2C0* p40;             // 0x40
    ProtoString_14132B2C0* p48;             // 0x48
    ProtoString_14132B2C0* p50;             // 0x50
    unsigned long long n58;                 // 0x58
    unsigned long long nMilliseconds;       // 0x60
    ProtoString_14132B2C0* p68;             // 0x68
    unsigned long long n70;                 // 0x70
    unsigned long long n78;                 // 0x78

    Record_1412CE8C0() : pVtbl(g_00000001417341E8)
    {
        GetEmptyString();
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        p38 = pEmpty;
        p40 = pEmpty;
        p48 = pEmpty;
        p50 = pEmpty;
        p68 = pEmpty;
        tBits = Bits_1412CE8C0();
        n58 = 0;
        nMilliseconds = 0;
        n70 = 0;
        n78 = 0;
    }
    ~Record_1412CE8C0()
    {
        pVtbl = g_00000001417341E8;
        reinterpret_cast<Message_14148EB70*>(this)->SharedDtor();
    }
    void SetName(const String_1400357E0& tText)
    {
        tBits.aHasBits[0] |= 1;
        if (p38 == g_0000000141CFBD30)
            p38 = reinterpret_cast<ProtoString_14132B2C0*>(new String_1400357E0);
        String_1400357E0* p = reinterpret_cast<String_1400357E0*>(p38);
        if (p != &tText)
            p->assign(tText.pData, tText.nSize);
    }
    void SetTime(unsigned long long n) { tBits.aHasBits[0] |= 0x40; nMilliseconds = n; }
};
struct Sink_1412CE8C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Write(const Record_1412CE8C0* pRecord);
};
struct Socket_1412CE8C0
{
    char a00[0x80];
    Sink_1412CE8C0* pSink;                          // 0x80
    String_1400357E0 tName;                 // 0x88
    char aB0[0xD8 - 0xB0];
    bool bClosed;                           // 0xD8
    ProtoString_14132B2C0* tAddress[5];     // 0xE0
    unsigned int nStart;                    // 0x108

    void Close(const ProtoString_14132B2C0* pReason);
};

// Once: writes the record of the connection that ends: its name, its address, how long it took and why it ended.
// 0x00000001412CE8C0
void Socket_1412CE8C0::Close(const ProtoString_14132B2C0* pReason)
{
    if (bClosed)
        return;
    bClosed = true;
    Record_1412CE8C0 tRecord;
    {
        const String_1400357E0 tFull = String_1400357E0("rpc-websocket ", 14).append(tName.pData, tName.nSize);
        tRecord.SetName(tFull);
    }
    sub_0000000140BB7BF0(reinterpret_cast<Message_140BB7BF0*>(&tRecord), reinterpret_cast<const ProtoString_14132B2C0*>(&tAddress));
    tRecord.SetTime((unsigned int)NowMilliseconds_1412CE8C0() - nStart);
    sub_00000001412CD560(reinterpret_cast<Message_1412CD560*>(&tRecord), pReason);
    pSink->Write(&tRecord);
}
