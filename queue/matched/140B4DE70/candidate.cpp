// Removes a span of a file from the dynamic container by the file's 16-byte key; logs the key in hex with the error's name when that
// fails, and returns the error mapped to its category.

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BC60B0(void* a0, void* a1, void* a2, int a3);   // 0x0000000140BC60B0
// iblis: differs the second argument is the text buffer's size here
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0

struct Key_140B4DE70
{
    unsigned long long aWords[2];
};
struct Span_140B4DE70
{
    unsigned long long nOffset;
    unsigned int nSize;
};
struct Files_140B66AD0;
int sub_0000000140B66AD0(Files_140B66AD0* pFiles, const Key_140B4DE70* pKey, unsigned long long nOffset, const Span_140B4DE70* pSpan, bool bFlag);   // 0x0000000140B66AD0

struct Store_140B4DE70
{
    char aUnk00[0x28];
    int nMode;                              // 0x28
    char aUnk2C[0x58 - 0x2C];
    char tFiles[0x10];                      // 0x58
    bool bOpen;                             // 0x68

    int RemoveSpan(const Key_140B4DE70& tKey, const Span_140B4DE70& tSpan)
    {
        if (!this || !bOpen)
            return 6;
        if (nMode == 2)
            return 5;
        Span_140B4DE70 tStored = tSpan;
        tStored.nOffset += 0x1E;
        int nError = sub_0000000140B66AD0((Files_140B66AD0*)tFiles, &tKey, tSpan.nOffset, &tStored, false);
        if (nError >= 2 && nError <= 3)
            return 0;
        return nError;
    }
};
extern const char* g_0000000141D1C710[];   // 0x0000000141D1C710

struct Container_140B4DE70
{
    char aUnk00[0xD0];
    Store_140B4DE70* pStore;                // 0xD0
};

// 0x0000000140B4DE70
unsigned char sub_0000000140B4DE70(Container_140B4DE70* pThis, const Key_140B4DE70* pKey, unsigned long long nOffset, unsigned int nSize)
{
    Span_140B4DE70 tSpan = { nOffset, nSize };
    Key_140B4DE70 tKey = *pKey;
    unsigned int nError = pThis->pStore->RemoveSpan(tKey, tSpan);
    if (nError)
    {
        char szKey[33];
        sub_0000000140BC60B0(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140B4DE70*>(pKey), 16);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to remove file span from dynamic container using key %s. Error (%u) : %s", szKey, nError, g_0000000141D1C710[nError]);
    }
    return sub_0000000140B31BB0(nError);
}
