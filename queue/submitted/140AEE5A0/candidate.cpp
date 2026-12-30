void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
extern const char* g_0000000141C2D560[];   // 0x0000000141C2D560
long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize);   // 0x0000000140B4BD10

struct Worker_140AF3DB0
{
    char aData[0x78];
    int sub_0000000140AF3DB0(const void* pKey, unsigned char nMode, void* pValue, void* pOld);   // 0x0000000140AF3DB0
};
struct Casc_140AEE700
{
    __forceinline Worker_140AF3DB0& Table(unsigned int n) { return aTables[n]; }
    char pad000[0x1C8];
    Worker_140AF3DB0 aTables[1];            // 0x1C8
};
unsigned int sub_0000000140AEE700(Casc_140AEE700* pThis, unsigned int nTable);   // 0x0000000140AEE700
// iblis: differs only the owner and the table are passed here; the original sets neither of the other two arguments, which the body doesn't read

// A key as text: two digits for each of its nine bytes.
struct KeyText_140AEE5A0
{
    char szText[19];

    explicit __forceinline KeyText_140AEE5A0(const void* pKey)
    {
        sub_0000000140B4BD10(szText, sizeof(szText), static_cast<const unsigned char*>(pKey), 9);
    }
};

// Updates a key in table nTable of the container index; a full table is written out and tried once more.
// 0x0000000140AEE5A0
int sub_0000000140AEE5A0(Casc_140AEE700* pThis, unsigned int nTable, const void* pKey, unsigned char nUpdate, void* pValue, void* pOld)
{
    int nError = pThis->Table(nTable).sub_0000000140AF3DB0(pKey, nUpdate, pValue, pOld);
    if (nError == 15)
    {
        nError = sub_0000000140AEE700(pThis, nTable);
        if (nError != 0)
        {
            sub_0000000140B57020("casc", 4, "<>", 0, "Failed to flush table '%u' during update.", nTable);
            return nError;
        }
        nError = pThis->Table(nTable).sub_0000000140AF3DB0(pKey, nUpdate, pValue, nullptr);
    }
    if (nUpdate == 3 && nError == 2)
        nError = 0;
    if (nError != 0)
        sub_0000000140B57020("casc", 4, "<>", 0, "Failed to update key mapping for key '%s' to update type %u. Error (%u): %s",
            KeyText_140AEE5A0(pKey).szText, nUpdate, nError, g_0000000141C2D560[(unsigned int)nError]);
    return nError;
}
