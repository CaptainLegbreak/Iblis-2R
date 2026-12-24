// Writes a file to the dynamic container by its 16-byte key; logs the key in hex with the error's name when that
// fails, and returns the error mapped to its category.
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B4BD10(void* a0, void* a1, void* a2, int a3);   // 0x0000000140B4BD10
// iblis: differs the second argument is the text buffer's size here
unsigned char sub_0000000140AB7BF0(unsigned int nGroup);   // 0x0000000140AB7BF0
struct Key_140AD39E0
{
    unsigned long long aWords[2];
};
struct Store_140AD39E0;
struct Data_140AD39E0
{
    const void* pData;                      // 0x00
    unsigned int nSize;                     // 0x08
};
unsigned int sub_0000000140AE5020(Store_140AD39E0* pStore, Key_140AD39E0* pKey, Data_140AD39E0* pData, void* pInfo);   // 0x0000000140AE5020
extern const char* g_0000000141C2D560[];   // 0x0000000141C2D560
struct Container_140AD39E0
{
    char aUnk00[0xD0];
    Store_140AD39E0* pStore;                // 0xD0
};
// 0x0000000140AD39E0
unsigned char sub_0000000140AD39E0(Container_140AD39E0* pThis, const Key_140AD39E0* pKey, void* pInfo,
                                   const void* pData, unsigned int nSize)
{
    Key_140AD39E0 tKey = *pKey;
    Data_140AD39E0 tData = { pData, nSize };
    unsigned int nError = sub_0000000140AE5020(pThis->pStore, &tKey, &tData, pInfo);
    if (nError)
    {
        char szKey[33];
        sub_0000000140B4BD10(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140AD39E0*>(pKey), 16);
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to write file to dynamic container using key %s. Error (%u): %s", szKey, nError, g_0000000141C2D560[nError]);
    }
    return sub_0000000140AB7BF0(nError);
}
