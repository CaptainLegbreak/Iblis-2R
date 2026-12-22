extern "C" void* __cdecl memset(void*, int, unsigned long long);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
#pragma intrinsic(memcpy)
void sub_00000001407D0100();   // 0x00000001407D0100
struct Allocator_14026DD00 { virtual void Slot0(); virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment); };
extern char g_0000000141D0B100[];   // 0x0000000141D0B100
unsigned char sub_00000001404C3EA0();   // 0x00000001404C3EA0

// A text message: its encoded size in bits, then the text itself.
struct Message_1402E0790
{
    int nBits;                      // 0x00
    int nTotalBits;                 // 0x04
    unsigned char nFlag;            // 0x08
    char aUnk09[0x18 - 0x09];
    char szText[0x100];             // 0x18
};

// Copies at most nCount characters of the text, cut to fit the buffer, and terminates it.
static __forceinline void CopyText_1402E0790(char* szDest, unsigned long long nDestSize, const char* szSource, unsigned long long nCount)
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
// 0x00000001402E0790
Message_1402E0790* sub_00000001402E0790(const char* szText, int nExtraBits)
{
    unsigned long long nLength = strlen(szText);
    if (!nLength)
        return nullptr;
    if (nLength >= 0xFF)
        nLength = 0xFE;
    sub_00000001407D0100();
    Message_1402E0790* pMessage = (Message_1402E0790*)((Allocator_14026DD00*)g_0000000141D0B100)->Alloc(sizeof(Message_1402E0790), 16);
    memset((void*)pMessage, 0, sizeof(Message_1402E0790));
    Message_1402E0790* volatile pDummy = 0; (void)pDummy;
    pMessage->nBits = (int)nLength * 8 + 0x7D;
    pMessage->nTotalBits = pMessage->nBits + nExtraBits;
    CopyText_1402E0790(pMessage->szText, sizeof(pMessage->szText), szText, nLength + 1);
    pMessage->szText[nLength + 1] = 0;
    pMessage->nFlag = sub_00000001404C3EA0();
    return pMessage;
}
