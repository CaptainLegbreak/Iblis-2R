struct Writer_1414F1ED0;

unsigned long long sub_0000000140BCA7D0(char* pBuffer, unsigned long long nBufferSize, int nFlag);   // 0x0000000140BCA7D0
// iblis: differs this caller passes a flag, widened from a byte, as a third argument in r8d
Writer_1414F1ED0* sub_000000014133FB90(void* pTarget);   // 0x000000014133FB90
void sub_000000014136DF90(Writer_1414F1ED0* pWriter, const char* szKey);   // 0x000000014136DF90
void sub_000000014136E050(Writer_1414F1ED0* pWriter, const char* szValue);   // 0x000000014136E050

struct Object_1414F1DA0
{
    char aUnk00[0x58];
    char tTarget[8];                        // 0x58
};

// Writes an entry under the given key: fills a 12-byte text buffer (with the flag passed on), terminates it, and
// writes the key and the text through the writer obtained from the object's member at +0x58.
// 0x00000001414F1DA0
void sub_00000001414F1DA0(Object_1414F1DA0* pObject, const char* szKey, bool bFlag)
{
    char szText[12];
    unsigned long long nLength = sub_0000000140BCA7D0(szText, sizeof(szText), bFlag);
    *(szText + (nLength < sizeof(szText) ? nLength : 0)) = '\0';
    Writer_1414F1ED0* pWriter = sub_000000014133FB90(pObject->tTarget);
    sub_000000014136DF90(pWriter, szKey);
    sub_000000014136E050(pWriter, szText);
}
