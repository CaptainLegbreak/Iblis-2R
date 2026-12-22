extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)
void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0
extern const char g_000000014178E598[];   // 0x000000014178E598

inline unsigned long long Length_141360720(const char* sz)
{
    return *sz != 0 ? strlen(sz) : 0;
}

struct String_141360720
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aLocal[16];                        // 0x18

    explicit String_141360720(const char* sz)
    {
        sub_000000014005CDA0(this, sz, Length_141360720(sz));
    }
};

struct ISource_141360720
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

struct Snapshot_141360720
{
    const void* pVtbl;                      // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    String_141360720 s30;                   // 0x30
    String_141360720 s58;                   // 0x58
    String_141360720 s80;                   // 0x80
    String_141360720 sA8;                   // 0xA8
    String_141360720 sD0;                   // 0xD0
    char tF8[0x8];                          // 0xF8

    Snapshot_141360720(ISource_141360720* pSource);
};

// Copies everything the source reports: four values, a number, five strings, then whatever it fills in at 0xF8.
// 0x0000000141360720
Snapshot_141360720::Snapshot_141360720(ISource_141360720* pSource)
    : pVtbl(g_000000014178E598),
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
