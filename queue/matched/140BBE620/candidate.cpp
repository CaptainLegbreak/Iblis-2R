struct sub_0000000140BBE620_Text
{
    const char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    unsigned long long nUnknown18;
    unsigned long long nUnknown20;
    unsigned long long nUnknown28;
};

struct sub_0000000140BBE620_TextRef
{
    const char* pData;
    unsigned long long nSize;
};

typedef void (*sub_0000000140BBE620_Callback)(void* pContext, int nKey, sub_0000000140BBE620_Text* pText);

struct sub_0000000140BBE620_Binding
{
    unsigned char aUnknown00[8];
    sub_0000000140BBE620_Callback pfnCallback;
    unsigned char aUnknown10[8];
    void* pContext;
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// 0x0000000140BBE620
void sub_0000000140BBE620(sub_0000000140BBE620_Binding* pBinding, const int* pKey, const sub_0000000140BBE620_TextRef* pTextRef)
{
    void* pContext = pBinding->pContext;
    sub_0000000140BBE620_Callback pfnCallback = pBinding->pfnCallback;
    sub_0000000140BBE620_Text text;
    sub_000000014005CDB0((String_1400357E0*)&text, (const char*)pTextRef->pData, pTextRef->nSize);
    pfnCallback(pContext, *pKey, &text);
}
