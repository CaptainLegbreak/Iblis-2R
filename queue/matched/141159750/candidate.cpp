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

struct Text_141159750
{
    char* pData;                    // 0x00
    long long nSize;                // 0x08
    unsigned long long nCapacity;   // 0x10, the top bit marks a buffer that is not owned
    char aInline[0x10];             // 0x18
};
Text_141159750* sub_0000000140ABA2C0(void* pSource, Text_141159750* pOut);   // 0x0000000140ABA2C0

// Converts the value to text, writes the text to the stream, frees the text when it owns its buffer and returns the
// stream.
// 0x0000000141159750
sub_0000000140326C60_Stream* sub_0000000141159750(sub_0000000140326C60_Stream* pStream, void* pSource)
{
    Text_141159750 tText;
    const Text_141159750* pText = sub_0000000140ABA2C0(pSource, &tText);
    sub_0000000140326C60_Stream* pResult = sub_0000000140326C60(pStream, pText->pData, pText->nSize);
    if (!(tText.nCapacity & 0x8000000000000000ull))
    {
        char* pData = tText.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
    return pResult;
}
