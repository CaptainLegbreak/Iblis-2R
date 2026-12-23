// Formats a string and appends it to the string an owner holds: on success the owner's pointer is replaced by the
// joined string; if the join fails the formatted copy is freed. Returns 0, or 27 (out of memory) when either step fails.
typedef char* va_list_140B7FED0;
extern "C" void __cdecl __va_start(va_list_140B7FED0*, ...);
#pragma intrinsic(__va_start)

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

char* sub_0000000140B96770(const char* szFormat, va_list_140B7FED0 args);   // 0x0000000140B96770
// iblis: differs returns the formatted string it allocates, which this caller keeps and frees
struct ListNode_140B7A880;
ListNode_140B7A880* sub_0000000140B7A880(ListNode_140B7A880* pHead, void* pData);   // 0x0000000140B7A880

// 0x0000000140B7FED0
int sub_0000000140B7FED0(char** pszString, const char* szFormat, ...)
{
    va_list_140B7FED0 args;
    __va_start(&args, szFormat);

    char* szJoined = nullptr;
    char* szFormatted = sub_0000000140B96770(szFormat, args);
    if (szFormatted)
    {
        szJoined = ((char*)sub_0000000140B7A880((ListNode_140B7A880*)(*pszString), (void*)szFormatted));
        if (szJoined)
            *pszString = szJoined;
        else
            gpfn_0000000141997548(szFormatted);
    }

    return szJoined ? 0 : 27;
}
