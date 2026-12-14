extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);   // 0x00000001415714E0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

struct View_1404DF960
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

void sub_000000014005CEC0(String_140035890* pString, unsigned long long nLength);   // 0x000000014005CEC0

// 0x00000001404DF960
String_140035890* sub_00000001404DF960(String_140035890* pString, const View_1404DF960* pView)
{
    pString->nSize = 0;
    pString->pData = pString->aBuffer;
    pString->nCapacity = 0x800000000000000F;
    pString->pData[0] = 0;
    unsigned long long nLength = pView->nLength;
    const char* pText = pView->pText;
    pString->nCapacity = 0x800000000000007C;
    sub_000000014005CEC0(pString, nLength);
    if (nLength != 0)
    {
        memcpy(pString->pData, pText, nLength);
    }
    pString->pData[nLength] = 0;
    pString->nSize = nLength;
    return pString;
}
