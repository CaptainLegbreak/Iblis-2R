// iblis: std:c++17
#include <string.h>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct TextString : String_1400357E0
{
    __forceinline TextString(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(this, pText, nLength);
    }
    __forceinline ~TextString()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    template <unsigned long long N>
    StringView_1401A9400(const char (&szText)[N]) : pData(szText), nSize(N - 1) {}
};
const char* StrGetStringByKey(const StringView_1401A9400* pName);   // 0x0000000140477D70
// iblis: differs the same function, seen through the types this unit names
// iblis: differs the same object under the type this unit uses
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// An empty button callback: no target, and its storage is freed through the UI heap if one was allocated.
struct MessageOptions_140CC7CC0
{
    unsigned long long n00;                 // 0x00
    unsigned long long n08;                 // 0x08
    void* pBuffer;                          // 0x10
    bool bFlag;                             // 0x18

    MessageOptions_140CC7CC0() : n00(0), n08(0), pBuffer(nullptr), bFlag(true) {}
    ~MessageOptions_140CC7CC0()
    {
        if (pBuffer)
            reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(pBuffer);
    }
};
void sub_00000001405E6BF0(const char* szText, const char* szButton, MessageOptions_140CC7CC0* pOptions);   // 0x00000001405E6BF0
// iblis: differs the same object under the type this unit uses

inline const char* UI_GetString(const StringView_1401A9400& tName)
{
    return StrGetStringByKey(&tName);
}

void sub_00000001405E58A0();   // 0x00000001405E58A0
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct IOnline_14007CA80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsOnline();
};
inline char* Registry_14007CA80()
{
    sub_0000000140B8B7B0();
    return (char*)sub_0000000140B8B7B0();
}

struct Kind_140476A80 { char aData[0xA8]; };
extern Kind_140476A80 g_0000000141D3AA98[];   // 0x0000000141D3AA98
extern int g_0000000141CF2414;   // 0x0000000141CF2414
unsigned int sub_0000000140476A80(Kind_140476A80* pKind);   // 0x0000000140476A80
void sub_00000001407551A0(unsigned int nLocale, const char* szCountry, int nLength);   // 0x00000001407551A0
extern unsigned long long g_00000001418A7058;   // 0x00000001418A7058

struct Source_14007CA80
{
    char unk0x00[8];
    int nId;                                // 0x08
};
struct Result_14007CA80
{
    int nId;                                // 0x00
    bool b04;                               // 0x04
    bool b05;                               // 0x05
    bool bShown;                            // 0x06
    const char* szText;                     // 0x08
};
struct ICallback_14007CA80
{
    virtual void Slot0();
    virtual void Call(const Result_14007CA80* pResult);
};
// A callback kept in place, or behind a pointer when the lowest bit is set.
struct Callback_14007CA80
{
    unsigned long long nTagged;             // 0x00

    __forceinline ICallback_14007CA80* Get()
    {
        if (*reinterpret_cast<unsigned char*>(this) & 1)
            return reinterpret_cast<ICallback_14007CA80*>(nTagged & ~1ull);
        return reinterpret_cast<ICallback_14007CA80*>(this);
    }
};
struct Request_14007CA80
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    char unk0x10[0x18];
    bool b28;                               // 0x28
    bool b29;                               // 0x29
    bool b2A;                               // 0x2A
    char unk0x2B[5];
    const char* szCountry;                  // 0x30
    int nCountryLength;                     // 0x38
    char unk0x3C[0x24];
    unsigned int n60;                       // 0x60
    bool b64;                               // 0x64
    char unk0x65[3];
    Source_14007CA80* pSource;              // 0x68
    Callback_14007CA80 tCallback;           // 0x70
};

// Handles the answer to a sign-in request: sets the country, or shows what went wrong, and tells the one who asked.
// 0x000000014007CA80
void sub_000000014007CA80(Request_14007CA80* pRequest)
{
    bool bShown = false;
    TextString tText(pRequest->pText, pRequest->nLength);
    if (!pRequest->b28 && (pRequest->b29 || pRequest->b2A))
    {
        sub_00000001407551A0(g_0000000141CF2414, pRequest->szCountry, pRequest->nCountryLength);
        if (sub_0000000140476A80(&g_0000000141D3AA98[(unsigned int)g_0000000141CF2414]) == 8)
        {
            if (g_00000001418A7058 != pRequest->n60)
                g_00000001418A7058 = pRequest->n60;
        }
    }
    else if (pRequest->b28)
    {
        sub_00000001405E58A0();
        bShown = true;
    }
    else if (!pRequest->b64)
    {
        sub_00000001405E58A0();
        bShown = true;
    }
    else
    {
        if (!pRequest->b2A)
        {
            sub_00000001405E58A0();
            if (!reinterpret_cast<IOnline_14007CA80*>(Registry_14007CA80() + 0x5085B8)->IsOnline())
            {
                const char* szText = UI_GetString("GoOnlineNotification");
                tText.assign(szText, *szText ? strlen(szText) : 0);
            }
        }
        {
            MessageOptions_140CC7CC0 tOptions;
            sub_00000001405E6BF0(tText.pData, UI_GetString("strOk"), &tOptions);
        }
        bShown = true;
    }
    Result_14007CA80 tResult;
    tResult.nId = pRequest->pSource->nId;
    tResult.b04 = pRequest->b29;
    tResult.b05 = pRequest->b2A;
    tResult.bShown = bShown;
    tResult.szText = tText.pData;
    pRequest->tCallback.Get()->Call(&tResult);
}
