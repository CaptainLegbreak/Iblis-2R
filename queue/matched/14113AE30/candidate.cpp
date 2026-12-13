struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60
sub_0000000140326C60_Stream* sub_0000000140326CD0(sub_0000000140326C60_Stream* pOut, const char* szText);   // 0x0000000140326CD0
// iblis: differs other units drop the returned stream, which this chain passes on
// the field separator, "|"
extern const char g_0000000141757BF4[];   // 0x0000000141757BF4
extern const char g_0000000141771FB4[];   // 0x0000000141771FB4

struct StringRef_14113AE30
{
    const char* pData;                      // 0x00
    long long nLength;                      // 0x08
};
struct Field_14113AE30
{
    const char* szName;                     // 0x00
    StringRef_14113AE30* pValue;            // 0x08
};
struct Writer_14113AE30
{
    char unk0x00[0xA0];
    char tStream[0x10];                     // 0xA0
};
// Appends "|name=value" for one field to the writer's stream and returns the writer.
// 0x000000014113AE30
Writer_14113AE30* sub_000000014113AE30(Writer_14113AE30* pWriter, Field_14113AE30* pField)
{
    sub_0000000140326C60_Stream* pStream = (sub_0000000140326C60_Stream*)pWriter->tStream;
    pStream = sub_0000000140326C60(pStream, g_0000000141757BF4, 1);
    pStream = sub_0000000140326CD0(pStream, pField->szName);
    pStream = sub_0000000140326C60(pStream, g_0000000141771FB4, 1);
    sub_0000000140326C60(pStream, pField->pValue->pData, pField->pValue->nLength);
    return pWriter;
}
