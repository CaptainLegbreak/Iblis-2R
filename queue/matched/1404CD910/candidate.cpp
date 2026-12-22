extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(memcpy)
extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_140035890(const char* szText)
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = '\0';
        unsigned long long nLength = *szText ? strlen(szText) : 0;
        nCapacity = 0x10;
        bNotOwned = 1;
        sub_000000014005CEC0(this, nLength);
        if (nLength)
            memcpy(pData, szText, nLength);
        pData[nLength] = '\0';
        nSize = nLength;
    }
    friend void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);
};
void sub_000000014005CEC0(String_140035890* pString, unsigned long long nCapacity);   // 0x000000014005CEC0

// A 0x58-byte string built from text by 0x140085BF0.
struct String_140085BF0
{
    char aData[0x58];

    String_140085BF0(const char* szText);   // 0x0000000140085BF0
};

extern const char g_0000000141736450[];   // 0x0000000141736450

struct Head_1404CD910
{
    virtual void Slot0();
    int n08;                                // 0x08
    long long n10;                          // 0x10
    Head_1404CD910() : n08(10), n10(0x7FFFFFFFFFFFFFFFll) {}
};
struct __declspec(novtable) Base_1404CD910 : Head_1404CD910
{
    long long n18;                          // 0x18
    char aUnk20[0x28];
    void* pOwner;                           // 0x48

    Base_1404CD910(void* pNewOwner) { n08 = 10; n10 = 0x7FFFFFFFFFFFFFFFll; pOwner = pNewOwner; }
};

struct Object_1404CD910 : Base_1404CD910
{
    String_140085BF0 tFirst;                // 0x50
    String_140085BF0 tSecond;               // 0xA8
    bool b100;                              // 0x100
    bool b101;                              // 0x101
    bool b102;                              // 0x102
    bool b103;                              // 0x103
    String_140035890 tName;                 // 0x108
    int n130Unused[2];
    int n138;                               // 0x138

    void Slot0() override;                  // 0x00000001404CDA40
    Object_1404CD910(void* pOwner, bool bFlag, const char* szFirst, const char* szSecond, const char* szName, int nValue);
};

// 0x00000001404CD910
Object_1404CD910::Object_1404CD910(void* pNewOwner, bool bFlag, const char* szFirst, const char* szSecond,
                                   const char* szName, int nValue)
    : Base_1404CD910(pNewOwner), tFirst((n18 = 1, szFirst)), tSecond(szSecond), b100(bFlag), b101(false), b102(false), b103(false), tName(szName),
      n138(nValue)
{
}
