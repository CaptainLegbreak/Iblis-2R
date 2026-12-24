struct Object_14148D950;

unsigned long long sub_0000000140B50430(char* pBuffer, unsigned long long nBufferSize);   // 0x0000000140B50430
struct Field_1412B90D0;
Object_14148D950* sub_00000001412B90D0(Field_1412B90D0* p);   // 0x00000001412B90D0
void sub_00000001412D5900(Object_14148D950* pWriter, const char* szKey);   // 0x00000001412D5900
void sub_00000001412DF300(Object_14148D950* pWriter, const char* szValue);   // 0x00000001412DF300

struct Object_1414638A0
{
    char aUnk00[0x58];
    char tTarget[8];                        // 0x58
};

// Writes the "http.connection_style" entry: fills a 12-byte text buffer, terminates it, and writes the key and the
// text through the writer obtained from the object's member at +0x58.
// 0x00000001414638A0
void sub_00000001414638A0(Object_1414638A0* pObject)
{
    char szText[12];
    unsigned long long nLength = sub_0000000140B50430(szText, sizeof(szText));
    *(szText + (nLength < sizeof(szText) ? nLength : 0)) = '\0';
    Object_14148D950* pWriter = sub_00000001412B90D0((Field_1412B90D0*)pObject->tTarget);
    sub_00000001412D5900(pWriter, "http.connection_style");
    sub_00000001412DF300(pWriter, szText);
}
