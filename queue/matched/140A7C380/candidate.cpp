// Skips the fields of a message with no known ones: every tag up to the end or an end-group tag is skipped.
struct CodedInput_14122C5C0
{
    void* pUnk00;                       // 0x00
    unsigned char* pCur;                // 0x08
    unsigned char* pEnd;                // 0x10
    char unk0x18[0x8];
    unsigned int nLastTag;              // 0x20

    unsigned int ReadTag();
};

unsigned int sub_0000000140A6B080(CodedInput_14122C5C0* pInput);   // 0x0000000140A6B080
bool sub_0000000140A7BF10(void* pInput, unsigned int nTag);   // 0x0000000140A7BF10
// iblis: differs the verified tree declares this void; the caller here tests its bool result (al) after the call

inline unsigned int CodedInput_14122C5C0::ReadTag()
{
    if (pCur < pEnd && *pCur < 0x80)
        nLastTag = *pCur++;
    else
        nLastTag = sub_0000000140A6B080(this);
    return nLastTag;
}

// 0x0000000140A7C380
bool sub_0000000140A7C380(CodedInput_14122C5C0* pInput)
{
    for (;;)
    {
        unsigned int nTag = pInput->ReadTag();
        if (nTag == 0 || (nTag & 7) == 4)
            return true;
        if (!sub_0000000140A7BF10(pInput, nTag))
            return false;
    }
}
