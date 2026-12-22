// Sets the object's error text (string at +0x80) to " Bind error: " followed by the given text.
struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct TextPair_140603940
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
String_140035890* sub_000000014005F130(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005F130
// iblis: differs returns the string pointer in rax; the verified declarations take void and have no return value
void* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
// iblis: differs typed view of the process allocator; the verified definition returns IAllocator_415AEB00*

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

inline void FreeString_14137FBB0(String_140035890* pString)
{
    if ((pString->nCapacity & 0x8000000000000000ULL) == 0)
    {
        char* pData = pString->pData;
        void* pAllocator = sub_0000000140BB4BD0();
        void** pVtable = *(void***)pAllocator;
        ((void (*)(void*, char*))pVtable[4])(pAllocator, pData);
    }
}

struct Connection_14137FBB0
{
    char unk0x00[0x80];
    String_140088E90 tError;                // 0x80
};

// 0x000000014137FBB0
void sub_000000014137FBB0(Connection_14137FBB0* pThis, const TextPair_140603940* pText)
{
    String_140035890 tMessage;
    {
        String_140035890 tPrefix;
        sub_000000014005CDA0(&tPrefix, " Bind error: ", 13);
        String_140035890* pJoined = sub_000000014005F130(&tPrefix, pText->pText, pText->nLength);
        sub_000000014005CDA0(&tMessage, pJoined->pData, pJoined->nSize);
        FreeString_14137FBB0(&tPrefix);
    }
    pThis->tError.MoveFrom(*(String_140088E90*)&tMessage);
    FreeString_14137FBB0(&tMessage);
}
