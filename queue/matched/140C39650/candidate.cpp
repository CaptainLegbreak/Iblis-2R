struct sub_0000000140C39650_Text
{
    const char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    unsigned long long nUnknown18;
    unsigned long long nUnknown20;
    unsigned long long nUnknown28;
};

struct sub_0000000140C39650_TextRef
{
    const char* pData;
    unsigned long long nSize;
};

typedef void (*sub_0000000140C39650_Callback)(void* pContext, int nKey, sub_0000000140C39650_Text* pText);

struct sub_0000000140C39650_Binding
{
    unsigned char aUnknown00[8];
    sub_0000000140C39650_Callback pfnCallback;
    unsigned char aUnknown10[8];
    void* pContext;
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// 0x0000000140C39650
void sub_0000000140C39650(sub_0000000140C39650_Binding* pBinding, const int* pKey, const sub_0000000140C39650_TextRef* pTextRef)
{
    void* pContext = pBinding->pContext;
    sub_0000000140C39650_Callback pfnCallback = pBinding->pfnCallback;
    sub_0000000140C39650_Text text;
    sub_000000014005CDA0((String_140035890*)&text, (const char*)pTextRef->pData, pTextRef->nSize);
    pfnCallback(pContext, *pKey, &text);
}
