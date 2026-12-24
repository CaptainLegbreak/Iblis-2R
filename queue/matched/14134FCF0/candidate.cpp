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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
struct DefaultAllocator
{
    const void* pVtbl;
};
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator_415AEB00* g_pAllocator;   // 0x0000000141F2E780
// iblis: differs the others declare it as IAllocator*, this function needs the members
inline IAllocator_415AEB00* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator_415AEB00*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
inline void* operator new(size_t nSize) { return GetAllocator()->Allocate(nSize, 16); }
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
    static void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
    void reserve(unsigned long long nRequired);   // 0x000000014005CEC0
};
struct ProtoString_1413B9650;
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
ProtoString_1413B9650* GetEmptyString();   // 0x0000000140713320
// iblis: differs the others declare it as string const&(), this function needs the members
struct D2FileTimeStrc
{
    unsigned int dwLowDateTime;             // 0x00
    unsigned int dwHighDateTime;            // 0x04
};
typedef void (*D2GetSystemTimeFn)(D2FileTimeStrc* pFileTime);
extern D2GetSystemTimeFn g_0000000141D1CA40;   // 0x0000000141D1CA40
extern const char g_0000000141820E88[];   // 0x0000000141820E88
// iblis: differs the others declare it as void*[], this function needs the members
struct Message_14151D1B0
{
    void SharedDtor();   // 0x000000014151D1B0
};
struct Message_140C32B60;
void sub_0000000140C32B60(Message_140C32B60* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32B60
struct Message_14134EE60;
void sub_000000014134EE60(Message_14134EE60* pThis, const ProtoString_1413B9650* pValue);   // 0x000000014134EE60
// The time since 1970.
inline std::chrono::nanoseconds Now_14134FCF0()
{
    D2FileTimeStrc tFile;
    g_0000000141D1CA40(&tFile);
    union { D2FileTimeStrc t; long long n; } tValue;
    tValue.t.dwHighDateTime = tFile.dwHighDateTime;
    tValue.t.dwLowDateTime = tFile.dwLowDateTime;
    typedef std::chrono::duration<long long, std::ratio<1, 10000000>> Ticks;
    std::chrono::nanoseconds t = Ticks(tValue.n);
    t -= Ticks(116444736000000000ll);
    return t;
}
inline long long NowMilliseconds_14134FCF0() { return std::chrono::duration_cast<std::chrono::milliseconds>(Now_14134FCF0()).count(); }
struct Bits_14134FCF0
{
    unsigned int aHasBits[1];               // 0x00
    int nCachedSize;                        // 0x04
};
struct Record_14134FCF0
{
    const void* pVtbl;                      // 0x00
    String_140035890 tUnknownFields;        // 0x08
    Bits_14134FCF0 tBits;                           // 0x30
    ProtoString_1413B9650* p38;             // 0x38
    ProtoString_1413B9650* p40;             // 0x40
    ProtoString_1413B9650* p48;             // 0x48
    ProtoString_1413B9650* p50;             // 0x50
    unsigned long long n58;                 // 0x58
    unsigned long long nMilliseconds;       // 0x60
    ProtoString_1413B9650* p68;             // 0x68
    unsigned long long n70;                 // 0x70
    unsigned long long n78;                 // 0x78

    Record_14134FCF0() : pVtbl(g_0000000141820E88)
    {
        GetEmptyString();
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        p38 = pEmpty;
        p40 = pEmpty;
        p48 = pEmpty;
        p50 = pEmpty;
        p68 = pEmpty;
        tBits = Bits_14134FCF0();
        n58 = 0;
        nMilliseconds = 0;
        n70 = 0;
        n78 = 0;
    }
    ~Record_14134FCF0()
    {
        pVtbl = g_0000000141820E88;
        reinterpret_cast<Message_14151D1B0*>(this)->SharedDtor();
    }
    void SetName(const String_140035890& tText)
    {
        tBits.aHasBits[0] |= 1;
        if (p38 == g_0000000141DEAF58)
            p38 = reinterpret_cast<ProtoString_1413B9650*>(new String_140035890);
        String_140035890* p = reinterpret_cast<String_140035890*>(p38);
        if (p != &tText)
            p->assign(tText.pData, tText.nSize);
    }
    void SetTime(unsigned long long n) { tBits.aHasBits[0] |= 0x40; nMilliseconds = n; }
};
struct Sink_14134FCF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Write(const Record_14134FCF0* pRecord);
};
struct Socket_14134FCF0
{
    char a00[0x80];
    Sink_14134FCF0* pSink;                          // 0x80
    String_140035890 tName;                 // 0x88
    char aB0[0xD8 - 0xB0];
    bool bClosed;                           // 0xD8
    ProtoString_1413B9650* tAddress[5];     // 0xE0
    unsigned int nStart;                    // 0x108

    void Close(const ProtoString_1413B9650* pReason);
};

// Once: writes the record of the connection that ends: its name, its address, how long it took and why it ended.
// 0x000000014134FCF0
void Socket_14134FCF0::Close(const ProtoString_1413B9650* pReason)
{
    if (bClosed)
        return;
    bClosed = true;
    Record_14134FCF0 tRecord;
    {
        const String_140035890 tFull = String_140035890("rpc-websocket ", 14).append(tName.pData, tName.nSize);
        tRecord.SetName(tFull);
    }
    sub_0000000140C32B60(reinterpret_cast<Message_140C32B60*>(&tRecord), reinterpret_cast<const ProtoString_1413B9650*>(&tAddress));
    tRecord.SetTime((unsigned int)NowMilliseconds_14134FCF0() - nStart);
    sub_000000014134EE60(reinterpret_cast<Message_14134EE60*>(&tRecord), pReason);
    pSink->Write(&tRecord);
}
