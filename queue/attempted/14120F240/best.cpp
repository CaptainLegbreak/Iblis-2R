// Protobuf message Clear(): when has-bit 0 is set, clears the sub-message at +0x18 through 0x140754770; then clears the
// has-bits and empties the unknown-field list (each 16-byte field deleted through the runtime).
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_14120F240
{
    unsigned long long aData[2];
};
struct UnknownFields_14120F240
{
    UnknownField_14120F240* pFields;
    unsigned long long nFields;                 // 0x08
};

void sub_0000000140A7D770(UnknownField_14120F240* pField);   // 0x0000000140A7D770
void sub_0000000140754770(void* pMessage);   // 0x0000000140754770

struct Message_14120F240
{
    void* pVtbl;
    UnknownFields_14120F240* pUnknownFields;    // 0x08
    unsigned int aHasBits[1];                   // 0x10
    char aUnk14[0x4];
    void* pSubMessage;                          // 0x18
};

// 0x000000014120F240
void sub_000000014120F240(Message_14120F240* pMessage)
{
    if ((pMessage->aHasBits[0] & 1) && pMessage->pSubMessage)
        sub_0000000140754770(pMessage->pSubMessage);
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    if (pMessage->pUnknownFields)
    {
        for (int i = 0; i < pMessage->pUnknownFields->nFields; ++i)
            sub_0000000140A7D770(&pMessage->pUnknownFields->pFields[i]);
        pMessage->pUnknownFields->nFields = 0;
    }
}
