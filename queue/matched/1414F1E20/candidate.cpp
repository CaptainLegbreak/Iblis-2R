struct Writer_1414F1ED0;
struct Object_14151BF90;
struct Field_14133FB90;
struct Message_14136DF90;

unsigned long long sub_0000000140BCAF80(char* pBuffer, unsigned long long nBufferSize, unsigned long long nValue);   // 0x0000000140BCAF80
Object_14151BF90* sub_000000014133FB90(Field_14133FB90* p);   // 0x000000014133FB90
void sub_000000014136DF90(Object_14151BF90* pThis, const char* pValue);   // 0x000000014136DF90
void sub_000000014136E050(Writer_1414F1ED0* pWriter, const char* szValue);   // 0x000000014136E050

// Writes a signed number as decimal text: a minus sign, then the digits of its magnitude.
__forceinline unsigned long long FormatSigned_1414F1E20(char* pBuffer, unsigned long long nBufferSize, long long nValue)
{
    if (nValue < 0)
    {
        *pBuffer = '-';
        return sub_0000000140BCAF80(pBuffer + 1, nBufferSize - 1, (unsigned long long)-nValue) + 1;
    }
    return sub_0000000140BCAF80(pBuffer, nBufferSize, (unsigned long long)nValue);
}

struct Object_1414F1E20
{
    char aUnk00[0x58];
    char tTarget[8];                        // 0x58
};

// Writes the "http.timeout" entry: the timeout, given in nanoseconds, in milliseconds as text.
// 0x00000001414F1E20
void sub_00000001414F1E20(Object_1414F1E20* pObject, void* pUnused, const long long* pTimeout)
{
    char szText[21];
    unsigned long long nLength = FormatSigned_1414F1E20(szText, sizeof(szText), *pTimeout / 1000000);
    *(szText + (nLength < sizeof(szText) ? nLength : 0)) = '\0';
    Object_14151BF90* pWriter = sub_000000014133FB90((Field_14133FB90*)pObject->tTarget);
    sub_000000014136DF90((Object_14151BF90*)((Message_14136DF90*)pWriter), "http.timeout");
    sub_000000014136E050((Writer_1414F1ED0*)pWriter, szText);
}
