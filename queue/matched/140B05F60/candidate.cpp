// Formats a string and appends it to the string an owner holds: on success the owner's pointer is replaced by the
// joined string; if the join fails the formatted copy is freed. Returns 0, or 27 (out of memory) when either step fails.
typedef char* va_list_140B05F60;
extern "C" void __cdecl __va_start(va_list_140B05F60*, ...);
#pragma intrinsic(__va_start)

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

char* sub_0000000140B1C800(const char* szFormat, va_list_140B05F60 args);   // 0x0000000140B1C800
// iblis: differs returns the formatted string it allocates, which this caller keeps and frees
struct ListNode_140B00910;
ListNode_140B00910* sub_0000000140B00910(ListNode_140B00910* pHead, void* pData);   // 0x0000000140B00910

// 0x0000000140B05F60
int sub_0000000140B05F60(char** pszString, const char* szFormat, ...)
{
    va_list_140B05F60 args;
    __va_start(&args, szFormat);

    char* szJoined = nullptr;
    char* szFormatted = sub_0000000140B1C800(szFormat, args);
    if (szFormatted)
    {
        szJoined = ((char*)sub_0000000140B00910((ListNode_140B00910*)(*pszString), (void*)szFormatted));
        if (szJoined)
            *pszString = szJoined;
        else
            gpfn_00000001418A86E8(szFormatted);
    }

    return szJoined ? 0 : 27;
}
