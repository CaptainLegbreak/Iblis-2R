// Duplicates a record of nine strings and a value: each set string is copied; if a copy fails, what was copied
// and the record are freed and the result is null.

typedef void* (*sub_0000000140B2C580_Alloc)(unsigned long long nCount, unsigned long long nSize);
extern sub_0000000140B2C580_Alloc g_00000001418A92D8;   // 0x00000001418A92D8
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_00000001418A8DF8;   // 0x00000001418A8DF8
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

struct Buffers_140B28160
{
    void* apBuffers[12];
};

void sub_0000000140B28160(Buffers_140B28160* pThis);   // 0x0000000140B28160

struct Record_140B291C0
{
    char* szString00;       // 0x00
    char* szString08;       // 0x08
    char* szString10;       // 0x10
    char* szString18;       // 0x18
    char* szString20;       // 0x20
    char* szString28;       // 0x28
    char* szString30;       // 0x30
    char* szString38;       // 0x38
    char* szString40;       // 0x40
    char* szString48;       // 0x48
    char* szString50;       // 0x50
    char* szString58;       // 0x58
    int nValue;             // 0x60
};

// 0x0000000140B291C0
Record_140B291C0* sub_0000000140B291C0(const Record_140B291C0* pSource)
{
    Record_140B291C0* pCopy = (Record_140B291C0*)g_00000001418A92D8(sizeof(Record_140B291C0), 1);
    if (pCopy)
    {
        if ((pSource->szString00 && !(pCopy->szString00 = gpfn_00000001418A8DF8(pSource->szString00)))
            || (pSource->szString08 && !(pCopy->szString08 = gpfn_00000001418A8DF8(pSource->szString08)))
            || (pSource->szString10 && !(pCopy->szString10 = gpfn_00000001418A8DF8(pSource->szString10)))
            || (pSource->szString18 && !(pCopy->szString18 = gpfn_00000001418A8DF8(pSource->szString18)))
            || (pSource->szString20 && !(pCopy->szString20 = gpfn_00000001418A8DF8(pSource->szString20)))
            || (pSource->szString30 && !(pCopy->szString30 = gpfn_00000001418A8DF8(pSource->szString30)))
            || (pSource->szString38 && !(pCopy->szString38 = gpfn_00000001418A8DF8(pSource->szString38)))
            || (pSource->szString40 && !(pCopy->szString40 = gpfn_00000001418A8DF8(pSource->szString40)))
            || (pSource->szString48 && !(pCopy->szString48 = gpfn_00000001418A8DF8(pSource->szString48))))
        {
            sub_0000000140B28160((Buffers_140B28160*)pCopy);
            gpfn_00000001418A86E8(pCopy);
            return nullptr;
        }

        pCopy->nValue = pSource->nValue;
    }
    return pCopy;
}
