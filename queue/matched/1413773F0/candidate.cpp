struct sub_0000000140326C60_Stream;
sub_0000000140326C60_Stream* sub_0000000140326C60(sub_0000000140326C60_Stream* pThis, const char* pData, long long nCount);   // 0x0000000140326C60

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    long long nSize;                // 0x08
    unsigned long long nCapacity;   // 0x10, the top bit marks a buffer that is not owned
    char aInline[0x10];             // 0x18
};
struct Address_13463A0;
String_140035890*sub_00000001413463A0(Address_13463A0*p,String_140035890*out);   // 0x00000001413463A0

// Converts the value to text, writes the text to the stream, frees the text when it owns its buffer and returns the
// stream.
// 0x00000001413773F0
sub_0000000140326C60_Stream* sub_00000001413773F0(sub_0000000140326C60_Stream* pStream, void* pSource)
{
    String_140035890 tText;
    const String_140035890* pText = sub_00000001413463A0((Address_13463A0*)pSource, &tText);
    sub_0000000140326C60_Stream* pResult = sub_0000000140326C60(pStream, pText->pData, pText->nSize);
    if (!(tText.nCapacity & 0x8000000000000000ull))
    {
        char* pData = tText.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    return pResult;
}
