// Parses a message with no known fields: every tag up to the end or an end-group tag is skipped into the unknown-field store.
struct CodedInput_14122C5C0
{
    void* pUnk00;                       // 0x00
    unsigned char* pCur;                // 0x08
    unsigned char* pEnd;                // 0x10
    char pad18[0x8];
    unsigned int nLastTag;              // 0x20

    unsigned int ReadTag();
};

struct Message_14122C5C0
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
};

unsigned int sub_0000000140A6B080(CodedInput_14122C5C0* pInput);   // 0x0000000140A6B080
bool sub_0000000140A6C870(void* pInput, unsigned int nTag, void* pUnknown);   // 0x0000000140A6C870
// iblis: differs the verified tree declares this void; the caller here tests its bool result (al) after the call

inline unsigned int CodedInput_14122C5C0::ReadTag()
{
    if (pCur < pEnd && static_cast<signed char>(*pCur) > 0)
    {
        nLastTag = *pCur;
        ++pCur;
        return nLastTag;
    }
    else
    {
        nLastTag = sub_0000000140A6B080(this);
        return nLastTag;
    }
}

// 0x000000014122C5C0
bool sub_000000014122C5C0(Message_14122C5C0* pThis, CodedInput_14122C5C0* pInput)
{
    for (;;)
    {
        unsigned int nTag = pInput->ReadTag();
        if (nTag == 0 || (nTag & 7) == 4)
            return true;
        if (!sub_0000000140A6C870(pInput, nTag, &pThis->pMetadata))
            return false;
    }
}
