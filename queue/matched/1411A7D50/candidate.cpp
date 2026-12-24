// Parses a message with no known fields: every tag up to the end or an end-group tag is skipped into the unknown-field store.
struct CodedInput_1411A7D50
{
    void* pUnk00;                       // 0x00
    unsigned char* pCur;                // 0x08
    unsigned char* pEnd;                // 0x10
    char pad18[0x8];
    unsigned int nLastTag;              // 0x20

    unsigned int ReadTag();
};

struct Message_1411A7D50
{
    const void* pVtbl;                  // 0x00
    void* pMetadata;                    // 0x08
};

unsigned int sub_00000001409F1370(CodedInput_1411A7D50* pInput);   // 0x00000001409F1370
bool sub_00000001409F2B60(void* pInput, unsigned int nTag, void* pUnknown);   // 0x00000001409F2B60
// iblis: differs the verified tree declares this void; the caller here tests its bool result (al) after the call

inline unsigned int CodedInput_1411A7D50::ReadTag()
{
    if (pCur < pEnd && static_cast<signed char>(*pCur) > 0)
    {
        nLastTag = *pCur;
        ++pCur;
        return nLastTag;
    }
    else
    {
        nLastTag = sub_00000001409F1370(this);
        return nLastTag;
    }
}

// 0x00000001411A7D50
bool sub_00000001411A7D50(Message_1411A7D50* pThis, CodedInput_1411A7D50* pInput)
{
    for (;;)
    {
        unsigned int nTag = pInput->ReadTag();
        if (nTag == 0 || (nTag & 7) == 4)
            return true;
        if (!sub_00000001409F2B60(pInput, nTag, &pThis->pMetadata))
            return false;
    }
}
