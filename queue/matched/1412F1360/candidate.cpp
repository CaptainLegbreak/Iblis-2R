// Sets the object's error text (string at +0x80) to " Bind error: " followed by the given text.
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

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

inline void FreeString_1412F1360(String_1400357E0* pString)
{
    if ((pString->nCapacity & 0x8000000000000000ULL) == 0)
    {
        char* pData = pString->pData;
        void* pAllocator = sub_0000000140B3AC60();
        void** pVtable = *(void***)pAllocator;
        ((void (*)(void*, char*))pVtable[4])(pAllocator, pData);
    }
}

struct Connection_1412F1360
{
    char unk0x00[0x80];
    String_14007A040 tError;                // 0x80
};

// 0x00000001412F1360
void sub_00000001412F1360(Connection_1412F1360* pThis, const TextPair_140594A70* pText)
{
    String_1400357E0 tMessage;
    {
        String_1400357E0 tPrefix;
        sub_000000014005CDB0(&tPrefix, " Bind error: ", 13);
        String_1400357E0* pJoined = sub_000000014005EEE0(&tPrefix, pText->pText, pText->nLength);
        sub_000000014005CDB0(&tMessage, pJoined->pData, pJoined->nSize);
        FreeString_1412F1360(&tPrefix);
    }
    pThis->tError.MoveFrom(*(String_14007A040*)&tMessage);
    FreeString_1412F1360(&tMessage);
}
