extern "C" void* __cdecl memset(void*, int, unsigned long long);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
#pragma intrinsic(memcpy)
void sub_000000014075F1C0();   // 0x000000014075F1C0
struct Allocator_140226DC0 { virtual void Slot0(); virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment); };
extern char g_0000000141C1BEE0[];   // 0x0000000141C1BEE0
unsigned char sub_0000000140477F20();   // 0x0000000140477F20

// A text message: its encoded size in bits, then the text itself.
struct Message_140296820
{
    int nBits;                      // 0x00
    int nTotalBits;                 // 0x04
    unsigned char nFlag;            // 0x08
    char aUnk09[0x18 - 0x09];
    char szText[0x100];             // 0x18
};

// Copies at most nCount characters of the text, cut to fit the buffer, and terminates it.
static __forceinline void CopyText_140296820(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount)
{
    const char* p = szSource;
    for (; p < szSource + nCount && *p; ++p)
    {
    }
    unsigned long long nLength = p - szSource;
    nLength = nLength < nDestSize - 1 ? nLength : nDestSize - 1;
    memcpy(szDest, szSource, nLength);
    szDest[nLength] = 0;
}

// Builds a text message from the string (at most 254 characters): its size in bits is 8 per character plus
// 125, with the extra bits added to the total; returns null for an empty string.
// 0x0000000140296820
Message_140296820* sub_0000000140296820(const char* szText, int nExtraBits)
{
    unsigned long long nLength = strlen(szText);
    if (!nLength)
        return nullptr;
    if (nLength >= 0xFF)
        nLength = 0xFE;
    sub_000000014075F1C0();
    Message_140296820* pMessage = (Message_140296820*)((Allocator_140226DC0*)g_0000000141C1BEE0)->Alloc(sizeof(Message_140296820), 16);
    memset((void*)pMessage, 0, sizeof(Message_140296820));
    Message_140296820* volatile pDummy = 0; (void)pDummy;
    pMessage->nBits = (int)nLength * 8 + 0x7D;
    pMessage->nTotalBits = pMessage->nBits + nExtraBits;
    CopyText_140296820(pMessage->szText, sizeof(pMessage->szText), szText, nLength + 1);
    pMessage->szText[nLength + 1] = 0;
    pMessage->nFlag = sub_0000000140477F20();
    return pMessage;
}
