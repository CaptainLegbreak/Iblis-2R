// A string with a 16-byte inline buffer.
struct String_141531690
{
    union
    {
        char aBuffer[16];
        char* pData;
    };                                  // 0x00
    unsigned long long nSize;           // 0x10
    unsigned long long nCapacity;       // 0x18

    const char* Data() const
    {
        const char* pResult = aBuffer;
        if (nCapacity >= 16)
            pResult = pData;
        return pResult;
    }
    void PushBack(char c);   // 0x00000001407C44D0
    String_141531690* Append(const char* sz, unsigned long long nLength);   // 0x0000000140BC1380
    String_141531690* Append(const String_141531690& tOther) { return Append(tOther.Data(), tOther.nSize); }
};

struct Builder_141531690
{
    char aUnknown00[0x20];
    String_141531690 tText;             // 0x20
    String_141531690 tSeparator;        // 0x40

    void Add(const String_141531690& tPart);
};

// Appends a part to the text: a line break first when the text doesn't already end in one, then the separator,
// unless the text ends in a space, in which case the part follows straight on.
// 0x0000000141531690
void Builder_141531690::Add(const String_141531690& tPart)
{
    if (tText.nSize)
    {
        char cLast = tText.Data()[tText.nSize - 1];
        if (cLast == ' ')
            goto AppendPart;
        if (cLast != '\n')
            tText.PushBack('\n');
    }
    tText.Append(tSeparator);
AppendPart:
    tText.Append(tPart);
}
