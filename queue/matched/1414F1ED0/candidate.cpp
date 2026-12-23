struct Object_14151BF90;

unsigned long long sub_0000000140BCA7D0(char* pBuffer, unsigned long long nBufferSize);   // 0x0000000140BCA7D0
struct Field_14133FB90;
Object_14151BF90* sub_000000014133FB90(Field_14133FB90* p);   // 0x000000014133FB90
void sub_000000014136DF90(Object_14151BF90* pWriter, const char* szKey);   // 0x000000014136DF90
void sub_000000014136E050(Object_14151BF90* pWriter, const char* szValue);   // 0x000000014136E050

struct Object_1414F1ED0
{
    char aUnk00[0x58];
    char tTarget[8];                        // 0x58
};

// Writes the "http.connection_style" entry: fills a 12-byte text buffer, terminates it, and writes the key and the
// text through the writer obtained from the object's member at +0x58.
// 0x00000001414F1ED0
void sub_00000001414F1ED0(Object_1414F1ED0* pObject)
{
    char szText[12];
    unsigned long long nLength = sub_0000000140BCA7D0(szText, sizeof(szText));
    *(szText + (nLength < sizeof(szText) ? nLength : 0)) = '\0';
    Object_14151BF90* pWriter = sub_000000014133FB90((Field_14133FB90*)pObject->tTarget);
    sub_000000014136DF90(pWriter, "http.connection_style");
    sub_000000014136E050(pWriter, szText);
}
