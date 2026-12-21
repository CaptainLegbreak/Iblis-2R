// Duplicates a record of nine strings and a value: each set string is copied; if a copy fails, what was copied
// and the record are freed and the result is null.

typedef void* (*sub_0000000140BA64F0_Alloc)(unsigned long long nCount, unsigned long long nSize);
extern sub_0000000140BA64F0_Alloc g_0000000141997AF8;   // 0x0000000141997AF8
typedef char* (*D2StrdupCallback)(const char* szString);
extern D2StrdupCallback gpfn_0000000141997938;   // 0x0000000141997938
typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548

struct Buffers_140BA20D0
{
    void* apBuffers[12];
};

void sub_0000000140BA20D0(Buffers_140BA20D0* pThis);   // 0x0000000140BA20D0

struct Record_140BA3130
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

// 0x0000000140BA3130
Record_140BA3130* sub_0000000140BA3130(const Record_140BA3130* pSource)
{
    Record_140BA3130* pCopy = (Record_140BA3130*)g_0000000141997AF8(sizeof(Record_140BA3130), 1);
    if (pCopy)
    {
        if ((pSource->szString00 && !(pCopy->szString00 = gpfn_0000000141997938(pSource->szString00)))
            || (pSource->szString08 && !(pCopy->szString08 = gpfn_0000000141997938(pSource->szString08)))
            || (pSource->szString10 && !(pCopy->szString10 = gpfn_0000000141997938(pSource->szString10)))
            || (pSource->szString18 && !(pCopy->szString18 = gpfn_0000000141997938(pSource->szString18)))
            || (pSource->szString20 && !(pCopy->szString20 = gpfn_0000000141997938(pSource->szString20)))
            || (pSource->szString30 && !(pCopy->szString30 = gpfn_0000000141997938(pSource->szString30)))
            || (pSource->szString38 && !(pCopy->szString38 = gpfn_0000000141997938(pSource->szString38)))
            || (pSource->szString40 && !(pCopy->szString40 = gpfn_0000000141997938(pSource->szString40)))
            || (pSource->szString48 && !(pCopy->szString48 = gpfn_0000000141997938(pSource->szString48))))
        {
            sub_0000000140BA20D0((Buffers_140BA20D0*)pCopy);
            gpfn_0000000141997548(pCopy);
            return nullptr;
        }

        pCopy->nValue = pSource->nValue;
    }
    return pCopy;
}
