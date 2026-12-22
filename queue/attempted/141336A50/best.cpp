// iblis: eh:sc
#include "D2R/Allocator.h"
IAllocator* D2_GetAllocator();   // 0x0000000140BB4BD0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    ~String_140035890() { if (!(nCapacity & 0x8000000000000000ull)) { char* pText = pData; D2_GetAllocator()->Free(pText); } }
};

struct String_140088E90;
void sub_0000000141337050(void* pClient, void* pUrl, String_140088E90* pMethod, void* pBody, void* pHeaders, void* pCallback, void* pOwner);   // 0x0000000141337050

// Sends an HTTP DELETE with an empty body.
// 0x0000000141336A50
void sub_0000000141336A50(void* pClient, void* pUrl, void* pOwner, void* pHeaders, void* pCallback) noexcept
{
    String_140035890 tBody(g_00000001415F6C40, 0);
    String_140035890 tMethod("DELETE", 6);
    sub_0000000141337050(pClient, pUrl, (String_140088E90*)&tMethod, &tBody, pHeaders, pCallback, pOwner);
}
