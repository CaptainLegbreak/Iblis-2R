// Reserves space for a file in the dynamic container and writes it there, under its 16-byte key; logs the key in hex with the error's name when that
// fails, and returns the error mapped to its category.
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140B4BD10(void* a0, void* a1, void* a2, int a3);   // 0x0000000140B4BD10
// iblis: differs the second argument is the text buffer's size here
unsigned char sub_0000000140AB7BF0(unsigned int nGroup);   // 0x0000000140AB7BF0
struct Key_140AD3D90
{
    unsigned long long aWords[2];
};
struct Store_140AD3D90;
unsigned int sub_0000000140AE4DD0(Store_140AD3D90* pStore, Key_140AD3D90* pKey, const void* pData, unsigned int nSize);   // 0x0000000140AE4DD0
extern const char* g_0000000141C2D560[];   // 0x0000000141C2D560
struct Container_140AD3D90
{
    char aUnk00[0xD0];
    Store_140AD3D90* pStore;                // 0xD0
};
// 0x0000000140AD3D90
unsigned char sub_0000000140AD3D90(Container_140AD3D90* pThis, const Key_140AD3D90* pKey, const void* pData,
                                   unsigned int nSize)
{
    Key_140AD3D90 tKey = *pKey;
    unsigned int nError = sub_0000000140AE4DD0(pThis->pStore, &tKey, pData, nSize);
    if (nError)
    {
        char szKey[33];
        sub_0000000140B4BD10(szKey, reinterpret_cast<void*>(sizeof(szKey)), const_cast<Key_140AD3D90*>(pKey), 16);
        sub_0000000140B57020("tact", 4, "<>", 0, "Failed to reserve and write file in dynamic container using key %s. Error (%u): %s", szKey, nError, g_0000000141C2D560[nError]);
    }
    return sub_0000000140AB7BF0(nError);
}
