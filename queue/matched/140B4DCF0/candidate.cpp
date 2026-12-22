// Reserves space for a file in the dynamic container and writes it there, under its 16-byte key; logs the key in hex with the error's name when that
// fails, and returns the error mapped to its category.
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BC60B0(void* a0, void* a1, void* a2, int a3);   // 0x0000000140BC60B0
// iblis: differs the second argument is the text buffer's size here
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0
struct Key_140B4DCF0
{
    unsigned long long aWords[2];
};
struct Store_140B4DCF0;
unsigned int sub_0000000140B5ED30(Store_140B4DCF0* pStore, Key_140B4DCF0* pKey, const void* pData, unsigned int nSize);   // 0x0000000140B5ED30
extern const char* g_0000000141D1C710[];   // 0x0000000141D1C710
struct Container_140B4DCF0
{
    char aUnk00[0xD0];
    Store_140B4DCF0* pStore;                // 0xD0
};
// 0x0000000140B4DCF0
unsigned char sub_0000000140B4DCF0(Container_140B4DCF0* pThis, const Key_140B4DCF0* pKey, const void* pData,
                                   unsigned int nSize)
{
    Key_140B4DCF0 tKey = *pKey;
    unsigned int nError = sub_0000000140B5ED30(pThis->pStore, &tKey, pData, nSize);
    if (nError)
    {
        char szKey[33];
        sub_0000000140BC60B0(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140B4DCF0*>(pKey), 16);
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Failed to reserve and write file in dynamic container using key %s. Error (%u): %s", szKey, nError, g_0000000141D1C710[nError]);
    }
    return sub_0000000140B31BB0(nError);
}
