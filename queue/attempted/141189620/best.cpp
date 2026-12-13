struct String_141189620
{
    char* pData;                                    // 0x00
    unsigned long long nSize;                       // 0x08
};
extern String_141189620* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct UnknownField_141189620
{
    void Delete();                                  // 0x0000000140A7D770
    unsigned long long nNumberAndType;              // 0x00
    void* pData;                                    // 0x08
};

struct UnknownFieldVector_141189620
{
    UnknownField_141189620* pData;                  // 0x00
    unsigned long long nSize;                       // 0x08
};

struct Message_141189620
{
    void* pVtable;                                  // 0x00
    UnknownFieldVector_141189620* pUnknownFields;   // 0x08
    unsigned int aHasBits[1];                       // 0x10
    char pad14[4];
    String_141189620* pName;                        // 0x18
    char pad20[8];
    int nValue;                                     // 0x28
};

// Generated Clear(): empties the string field unless it is the shared empty string,
// zeroes the int field, then resets the has-bits and the unknown-field set.
// 0x0000000141189620
void sub_0000000141189620(Message_141189620* pMessage)
{
    if (pMessage->aHasBits[0] & 1)
    {
        String_141189620* pName = pMessage->pName;
        if (pName != g_0000000141DEAF58)
        {
            pName->pData[0] = 0;
            pName->nSize = 0;
        }
    }
    pMessage->nValue = 0;
    pMessage->aHasBits[0] = 0;
    if (pMessage->pUnknownFields)
    {
        for (int i = 0; i < pMessage->pUnknownFields->nSize; i++)
            pMessage->pUnknownFields->pData[i].Delete();
        pMessage->pUnknownFields->nSize = 0;
    }
}
