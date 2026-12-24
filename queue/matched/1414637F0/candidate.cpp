struct Writer_1414638A0;
struct Object_14148D950;
struct Field_1412B90D0;
struct Message_1412D5900;

unsigned long long sub_0000000140B50BE0(char* pBuffer, unsigned long long nBufferSize, unsigned long long nValue);   // 0x0000000140B50BE0
Object_14148D950* sub_00000001412B90D0(Field_1412B90D0* p);   // 0x00000001412B90D0
void sub_00000001412D5900(Object_14148D950* pThis, const char* pValue);   // 0x00000001412D5900
void sub_00000001412DF300(Writer_1414638A0* pWriter, const char* szValue);   // 0x00000001412DF300

// Writes a signed number as decimal text: a minus sign, then the digits of its magnitude.
__forceinline unsigned long long FormatSigned_1414637F0(char* pBuffer, unsigned long long nBufferSize, long long nValue)
{
    if (nValue < 0)
    {
        *pBuffer = '-';
        return sub_0000000140B50BE0(pBuffer + 1, nBufferSize - 1, (unsigned long long)-nValue) + 1;
    }
    return sub_0000000140B50BE0(pBuffer, nBufferSize, (unsigned long long)nValue);
}

struct Object_1414637F0
{
    char aUnk00[0x58];
    char tTarget[8];                        // 0x58
};

// Writes the "http.timeout" entry: the timeout, given in nanoseconds, in milliseconds as text.
// 0x00000001414637F0
void sub_00000001414637F0(Object_1414637F0* pObject, void* pUnused, const long long* pTimeout)
{
    char szText[21];
    unsigned long long nLength = FormatSigned_1414637F0(szText, sizeof(szText), *pTimeout / 1000000);
    *(szText + (nLength < sizeof(szText) ? nLength : 0)) = '\0';
    Object_14148D950* pWriter = sub_00000001412B90D0((Field_1412B90D0*)pObject->tTarget);
    sub_00000001412D5900((Object_14148D950*)((Message_1412D5900*)pWriter), "http.timeout");
    sub_00000001412DF300((Writer_1414638A0*)pWriter, szText);
}
