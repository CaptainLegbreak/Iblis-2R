// iblis: std:c++17
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pObject, const char* pData, unsigned long long nSize);   // 0x000000014005CDB0
extern const char g_00000001416A10A8[];                                                // 0x00000001416A10A8

inline unsigned long long Length_1412D5C50(const char* sz)
{
    return *sz != 0 ? strlen(sz) : 0;
}

struct String_1412D5C50
{
    char* pData;                  // 0x00
    unsigned long long nSize;     // 0x08
    unsigned long long nCapacity; // 0x10
    char aLocal[16];              // 0x18

    explicit String_1412D5C50(const char* sz)
    {
        sub_000000014005CDB0((String_1400357E0*)this, (const char*)sz, Length_1412D5C50(sz));
    }
};

struct ISource_1412D5C50
{
    virtual void* Get0();
    virtual void* Get1();
    virtual void* Get2();
    virtual void* Get3();
    virtual int Get4();
    virtual const char* GetText5();
    virtual const char* GetText6();
    virtual const char* GetText7();
    virtual const char* GetText8();
    virtual const char* GetText9();
    virtual void Fill(void* pOut);
};

struct Snapshot_1412D5C50
{
    const void* pVtbl;    // 0x00
    void* p08;            // 0x08
    void* p10;            // 0x10
    void* p18;            // 0x18
    void* p20;            // 0x20
    int n28;              // 0x28
    String_1412D5C50 s30; // 0x30
    String_1412D5C50 s58; // 0x58
    String_1412D5C50 s80; // 0x80
    String_1412D5C50 sA8; // 0xA8
    String_1412D5C50 sD0; // 0xD0
    char tF8[0x8];        // 0xF8

    Snapshot_1412D5C50(ISource_1412D5C50* pSource);
};

// Copies everything the source reports: four values, a number, five strings, then whatever it fills in at 0xF8.
// 0x00000001412D5C50
Snapshot_1412D5C50::Snapshot_1412D5C50(ISource_1412D5C50* pSource)
    : pVtbl(g_00000001416A10A8),
      p08(pSource->Get0()),
      p10(pSource->Get1()),
      p18(pSource->Get2()),
      p20(pSource->Get3()),
      n28(pSource->Get4()),
      s30(pSource->GetText5()),
      s58(pSource->GetText6()),
      s80(pSource->GetText7()),
      sA8(pSource->GetText8()),
      sD0(pSource->GetText9())
{
    pSource->Fill(tF8);
}
