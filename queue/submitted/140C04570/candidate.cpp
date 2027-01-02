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
struct Text_140C04570
{
    ~Text_140C04570()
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

struct String_1400357E0 : Text_140C04570<16>
{
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(String_1400357E0&& tOther);
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

struct String256_140C04570 : Text_140C04570<256>
{
    String256_140C04570()
    {
        pData = aBuffer;
        nCapacity = 0x80000000000000FFull;
        nSize = 0;
        aBuffer[0] = 0;
    }
};

// What the listener is told: what happened, with the error and its text.
struct Event_140C04570
{
    Event_140C04570(int nTypeIn, int nErrorIn, const String_1400357E0& tTextIn) : tText() { nType = nTypeIn; nError = nErrorIn; reinterpret_cast<String_1400357E0*>(&tText)->assign(tTextIn.pData, tTextIn.nSize); }

    int nType;                      // 0x00
    int nError;                     // 0x04
    String256_140C04570 tText;      // 0x08
};

// A callback kept in place, or on the heap when bit 0 of its first word is set.
struct Callback_140C04570
{
    virtual void Destroy(bool bFree);
    virtual void Invoke(const Event_140C04570& tEvent);
};

union StoredCallback_140C04570
{
    unsigned char bHeap : 1;
    unsigned long long nValue;

    Callback_140C04570* Get()
    {
        return bHeap ? (Callback_140C04570*)(nValue & ~1ull) : (Callback_140C04570*)this;
    }
};

struct BGSInterface_140C04570
{
    void CancelLogin();

    char pad000000[0x508188];
    std::atomic<int> nRequest;              // 0x508188
    char pad50818C[0x4];
    std::atomic<void*> pRequest;            // 0x508190
    std::atomic<int> nState;                // 0x508198
    char pad50819C[0x6C];
    StoredCallback_140C04570 tListener;     // 0x508208
};

// The login was canceled: the state goes to 6, the request is dropped, and the listener is told.
// Inlined across files (LTCG).
inline void BGSInterface_140C04570::CancelLogin()
{
    nState = 6;
    nRequest = -1;
    pRequest = nullptr;
    if (tListener.Get())
    {
        Event_140C04570 tEvent(2, 0, String_1400357E0("Login canceled by user.", 23));
        tListener.Get()->Invoke(tEvent);
    }
}

struct BGSLoginCallback_140C04570
{
    void OnCanceled(int nKind);

    char pad00[0x60];
    BGSInterface_140C04570* pInterface;     // 0x60
};

// The login service reports a canceled login; kind 9 means that none was in progress.
// 0x0000000140C04570
void BGSLoginCallback_140C04570::OnCanceled(int nKind)
{
    if (nKind != 9)
        pInterface->CancelLogin();
    else
        sub_0000000140B57020("\"BGSLoginCallback\"", 4, "<>", 0, "Cannot cancel a login that is not in progress.");
}
