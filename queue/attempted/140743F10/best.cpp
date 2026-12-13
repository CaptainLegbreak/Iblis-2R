extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct UnknownField_140743F10
{
    void Delete();                                  // 0x0000000140A7D770
    unsigned long long nNumberAndType;              // 0x00
    void* pData;                                    // 0x08
};

struct UnknownFieldVector_140743F10
{
    UnknownField_140743F10* pData;                  // 0x00
    unsigned long long nSize;                       // 0x08
};

struct SubMessage_140743F10;
void sub_0000000140748E70(SubMessage_140743F10* pMessage);   // 0x0000000140748E70

struct Message_140743F10
{
    void* pVtable;                                  // 0x00
    UnknownFieldVector_140743F10* pUnknownFields;   // 0x08
    unsigned int aHasBits[1];                       // 0x10
    char pad14[4];
    SubMessage_140743F10* pSub;                     // 0x18
    int nField20;                                   // 0x20
    int nField24;                                   // 0x24
    int nField28;                                   // 0x28
    int nField2C;                                   // 0x2C
    int nField30;                                   // 0x30
};

// Generated Clear(): resets the scalar fields and the sub-message, the has-bits
// and the unknown-field set.
// 0x0000000140743F10
void sub_0000000140743F10(Message_140743F10* pMessage)
{
    if (pMessage->aHasBits[0] & 63)
    {
        memset(&pMessage->nField20, 0, (char*)&pMessage->nField30 - (char*)&pMessage->nField20 + sizeof(pMessage->nField30));
        if (pMessage->aHasBits[0] & 1)
        {
            if (pMessage->pSub)
                sub_0000000140748E70(pMessage->pSub);
        }
    }
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    if (pMessage->pUnknownFields)
    {
        for (int i = 0; i < pMessage->pUnknownFields->nSize; i++)
            pMessage->pUnknownFields->pData[i].Delete();
        pMessage->pUnknownFields->nSize = 0;
    }
}
