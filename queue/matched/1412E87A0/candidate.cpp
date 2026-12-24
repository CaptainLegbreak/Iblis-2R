struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    long long nSize;                // 0x08
    unsigned long long nCapacity;   // 0x10, the top bit marks a buffer that is not owned
    char aInline[0x10];             // 0x18
};
struct Address_13463A0;
String_1400357E0*sub_00000001412BF6B0(Address_13463A0*p,String_1400357E0*out);   // 0x00000001412BF6B0

// Converts the value to text, writes the text to the stream, frees the text when it owns its buffer and returns the
// stream.
// 0x00000001412E87A0
sub_00000001402DD770_Stream* sub_00000001412E87A0(sub_00000001402DD770_Stream* pStream, void* pSource)
{
    String_1400357E0 tText;
    const String_1400357E0* pText = sub_00000001412BF6B0((Address_13463A0*)pSource, &tText);
    sub_00000001402DD770_Stream* pResult = sub_00000001402DD770(pStream, pText->pData, pText->nSize);
    if (!(tText.nCapacity & 0x8000000000000000ull))
    {
        char* pData = tText.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
    return pResult;
}
