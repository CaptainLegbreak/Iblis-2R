struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770
sub_00000001402DD770_Stream* sub_00000001402DD7E0(sub_00000001402DD770_Stream* pOut, const char* szText);   // 0x00000001402DD7E0
// iblis: differs other units drop the returned stream, which this chain passes on
// the field separator, "|"

struct StringRef_1410B67F0
{
    const char* pData;                      // 0x00
    long long nLength;                      // 0x08
};
struct Field_1410B67F0
{
    const char* szName;                     // 0x00
    StringRef_1410B67F0* pValue;            // 0x08
};
struct Writer_1410B67F0
{
    char unk0x00[0xA0];
    char tStream[0x10];                     // 0xA0
};
// Appends "|name=value" for one field to the writer's stream and returns the writer.
// 0x00000001410B67F0
Writer_1410B67F0* sub_00000001410B67F0(Writer_1410B67F0* pWriter, Field_1410B67F0* pField)
{
    sub_00000001402DD770_Stream* pStream = (sub_00000001402DD770_Stream*)pWriter->tStream;
    pStream = sub_00000001402DD770(pStream, "|", 1);
    pStream = sub_00000001402DD7E0(pStream, pField->szName);
    pStream = sub_00000001402DD770(pStream, "=", 1);
    sub_00000001402DD770(pStream, pField->pValue->pData, pField->pValue->nLength);
    return pWriter;
}
