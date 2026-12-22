// 0x00000001402391C0  append one line of text to the log file, when logging is on
#include <stdio.h>
#include <string.h>

unsigned long long sub_0000000140238060(char* pBuffer, const char* pText, unsigned long long nSize);   // 0x0000000140238060
_iobuf* sub_0000000140BBA8F0(const char* szPath, const char* szMode);   // 0x0000000140BBA8F0
extern const char g_0000000141718A84[];   // 0x0000000141718A84

struct Log_1402391C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int IsEnabled();

    char pad08[0xD8];
    FILE* pFile;                            // 0xE0
    char szPath[0x104];                     // 0xE8

    bool sub_00000001402391C0(const char* szText);
};

__forceinline unsigned long long StrCopy_1402391C0(char* szDest, unsigned long long nSize, const char* szSource)
{
    unsigned long long nLength = strlen(szSource);
    if (nSize)
    {
        unsigned long long nCopy = nLength < nSize - 1 ? nLength : nSize - 1;
        memcpy(szDest, szSource, nCopy);
        szDest[nCopy] = 0;
    }
    return nLength;
}

// 0x00000001402391C0
bool Log_1402391C0::sub_00000001402391C0(const char* szText)
{
    if (!szText || !*szText || !IsEnabled())
        return false;

    char szLine[0x100];
    bool bResult = false;
    StrCopy_1402391C0(szLine, sizeof(szLine), szText);
    sub_0000000140238060(szLine, g_0000000141718A84, sizeof(szLine));

    pFile = sub_0000000140BBA8F0(szPath, "at+");
    if (pFile)
    {
        fwrite(szLine, strlen(szLine), 1, pFile);
        bResult = fclose(pFile) == 0;
    }
    return bResult;
}
