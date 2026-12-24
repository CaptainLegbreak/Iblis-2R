// Removes a span of a file from the dynamic container by the file's 16-byte key; logs the key in hex with the error's name when that
// fails, and returns the error mapped to its category.

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B4BD10(void* a0, void* a1, void* a2, int a3);   // 0x0000000140B4BD10
// iblis: differs the second argument is the text buffer's size here
unsigned char sub_0000000140AB7BF0(unsigned int nGroup);   // 0x0000000140AB7BF0

struct Key_140AD3F10
{
    unsigned long long aWords[2];
};
struct Span_140AD3F10
{
    unsigned long long nOffset;
    unsigned int nSize;
};
struct Files_140AECB60;
int sub_0000000140AECB60(Files_140AECB60* pFiles, const Key_140AD3F10* pKey, unsigned long long nOffset, const Span_140AD3F10* pSpan, bool bFlag);   // 0x0000000140AECB60

struct Store_140AD3F10
{
    char aUnk00[0x28];
    int nMode;                              // 0x28
    char aUnk2C[0x58 - 0x2C];
    char tFiles[0x10];                      // 0x58
    bool bOpen;                             // 0x68

    int RemoveSpan(const Key_140AD3F10& tKey, const Span_140AD3F10& tSpan)
    {
        if (!this || !bOpen)
            return 6;
        if (nMode == 2)
            return 5;
        Span_140AD3F10 tStored = tSpan;
        tStored.nOffset += 0x1E;
        int nError = sub_0000000140AECB60((Files_140AECB60*)tFiles, &tKey, tSpan.nOffset, &tStored, false);
        if (nError >= 2 && nError <= 3)
            return 0;
        return nError;
    }
};
extern const char* g_0000000141C2D560[];   // 0x0000000141C2D560

struct Container_140AD3F10
{
    char aUnk00[0xD0];
    Store_140AD3F10* pStore;                // 0xD0
};

// 0x0000000140AD3F10
unsigned char sub_0000000140AD3F10(Container_140AD3F10* pThis, const Key_140AD3F10* pKey, unsigned long long nOffset, unsigned int nSize)
{
    Span_140AD3F10 tSpan = { nOffset, nSize };
    Key_140AD3F10 tKey = *pKey;
    unsigned int nError = pThis->pStore->RemoveSpan(tKey, tSpan);
    if (nError)
    {
        char szKey[33];
        sub_0000000140B4BD10(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140AD3F10*>(pKey), 16);
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to remove file span from dynamic container using key %s. Error (%u) : %s", szKey, nError, g_0000000141C2D560[nError]);
    }
    return sub_0000000140AB7BF0(nError);
}
