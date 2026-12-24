// Sets the object's error text (string at +0x00) to "Read Error: " followed by the given text and tells its
// listener.
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct TextPair_140594A70
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
String_1400357E0* sub_000000014005EEE0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
// iblis: differs returns the string pointer in rax; the verified declarations take void and have no return value
void* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs typed view of the process allocator; the verified definition returns IAllocator_415AEB00*

struct String_1412CE8C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void sub_00000001412CE8C0(String_1412CE8C0& tOther);   // 0x00000001412CE8C0
};

inline void FreeString_1412CE660(String_1400357E0* pString)
{
    if ((pString->nCapacity & 0x8000000000000000ULL) == 0)
    {
        char* pData = pString->pData;
        void* pAllocator = sub_0000000140B3AC60();
        void** pVtable = *(void***)pAllocator;
        ((void (*)(void*, char*))pVtable[4])(pAllocator, pData);
    }
}

struct Listener_1412CE660
{
    virtual void Slot0();
    virtual void OnError();
};
struct Connection_1412CE660
{
    String_1412CE8C0 tError;                // 0x00
    char unk0x28[0xB0 - 0x28];
    Listener_1412CE660* pListener;           // 0xB0
};

// 0x00000001412CE660
void sub_00000001412CE660(Connection_1412CE660* pThis, const TextPair_140594A70* pText)
{
    String_1400357E0 tMessage;
    {
        String_1400357E0 tPrefix;
        sub_000000014005CDB0(&tPrefix, "Read Error: ", 12);
        String_1400357E0* pJoined = sub_000000014005EEE0(&tPrefix, pText->pText, pText->nLength);
        sub_000000014005CDB0(&tMessage, pJoined->pData, pJoined->nSize);
        FreeString_1412CE660(&tPrefix);
    }
    pThis->tError.sub_00000001412CE8C0(*(String_1412CE8C0*)&tMessage);
    FreeString_1412CE660(&tMessage);
    if (pThis->pListener)
        pThis->pListener->OnError();
}
