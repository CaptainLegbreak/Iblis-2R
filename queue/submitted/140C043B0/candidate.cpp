// iblis: std:c++17
#include <atomic>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

template<unsigned long long nRoom>
struct Text_140BBBF00
{
    ~Text_140BBBF00()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[nRoom];            // 0x18
};

struct String_1400357E0 : Text_140BBBF00<16>
{
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(String_1400357E0&& tOther);
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct String256_140BBBF00 : Text_140BBBF00<256>
{
    String256_140BBBF00()
    {
        pData = aBuffer;
        nCapacity = 0x80000000000000FFull;
        nSize = 0;
        aBuffer[0] = 0;
    }
};

// What the listener is told: that the connection failed, with the error and its text.
struct Event_140BBBF00
{
    Event_140BBBF00(int nTypeIn, int nErrorIn, const String_1400357E0& tTextIn) : tText() { nType = nTypeIn; nError = nErrorIn; reinterpret_cast<String_1400357E0*>(&tText)->assign(tTextIn.pData, tTextIn.nSize); }

    int nType;                      // 0x00
    int nError;                     // 0x04
    String256_140BBBF00 tText;      // 0x08
};

// A callback kept in place, or on the heap when bit 0 of its first word is set.
struct Callback_140BBBF00
{
    virtual void Destroy(bool bFree);
    virtual void Invoke(const Event_140BBBF00& tEvent);
};

union StoredCallback_140BBBF00
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Callback_140BBBF00* Get()
    {
        return bHeap ? (Callback_140BBBF00*)(nValue & ~1ull) : (Callback_140BBBF00*)this;
    }
};

struct BGSInterface_140C043B0
{
    void sub_0000000140BBD130(int nErrorIn, String_1400357E0 tText);   // 0x0000000140BBD130
    void LoginFailed(int nErrorIn, String_1400357E0 tText);

    char pad000000[0x508198];
    std::atomic<int> nState;                // 0x508198
    char pad50819C[0x2C];
    int nError;                             // 0x5081C8
    char pad5081CC[0x4];
    String_1400357E0 tErrorText;            // 0x5081D0
    char pad5081F8[0x10];
    StoredCallback_140BBBF00 tListener;     // 0x508208
};

// The login failed with the given error and text: both are kept, the state goes from 3 to 6, and the listener is told.
// Inlined across files (LTCG).
inline void BGSInterface_140C043B0::LoginFailed(int nErrorIn, String_1400357E0 tText)
{
    int nExpected = 3;
    nError = nErrorIn;
    tErrorText.assign(tText.pData, tText.nSize);
    if (nState.compare_exchange_strong(nExpected, 6))
    {
        if (tListener.Get())
        {
            Event_140BBBF00 tEvent(1, nErrorIn, tText);
            tListener.Get()->Invoke(tEvent);
        }
    }
    else
        sub_0000000140B57020("BGSInterface", 4, "<>", 0, "Failed login while not pending login state! [Error %d with message %s]", nErrorIn, tText.pData);
}

struct StringView_140C043B0
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

struct BGSLoginCallback_140C043B0
{
    void OnError(int nKind, int nError, const StringView_140C043B0& tText);

    char pad00[0x60];
    BGSInterface_140C043B0* pInterface;     // 0x60
};

// The login service reports an error; kind 9 has its own handling, any other means that the login failed.
// 0x0000000140C043B0
void BGSLoginCallback_140C043B0::OnError(int nKind, int nError, const StringView_140C043B0& tText)
{
    if (nKind != 9)
        pInterface->LoginFailed(nError, String_1400357E0(tText.pData, tText.nSize));
    else
        pInterface->sub_0000000140BBD130(nError, String_1400357E0(tText.pData, tText.nSize));
}
