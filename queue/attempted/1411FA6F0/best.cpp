// Protobuf message Clear(): when has-bit 0 is set, clears the sub-message at +0x18 through 0x1411A7C40; then clears the
// has-bits and empties the unknown-field list (each 16-byte field deleted through the runtime).
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_1411FA6F0
{
    unsigned long long aData[2];
};
struct UnknownFields_1411FA6F0
{
    UnknownField_1411FA6F0* pFields;
    unsigned long long nFields;                 // 0x08
};

void sub_0000000140A7D770(UnknownField_1411FA6F0* pField);   // 0x0000000140A7D770
void sub_00000001411A7C40(void* pMessage);   // 0x00000001411A7C40

struct Message_1411FA6F0
{
    void* pVtbl;
    UnknownFields_1411FA6F0* pUnknownFields;    // 0x08
    unsigned int aHasBits[1];                   // 0x10
    char aUnk14[0x4];
    void* pSubMessage;                          // 0x18
};

// 0x00000001411FA6F0
void sub_00000001411FA6F0(Message_1411FA6F0* pMessage)
{
    if ((pMessage->aHasBits[0] & 1) && pMessage->pSubMessage)
        sub_00000001411A7C40(pMessage->pSubMessage);
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    if (pMessage->pUnknownFields)
    {
        for (int i = 0; i < pMessage->pUnknownFields->nFields; ++i)
            sub_0000000140A7D770(&pMessage->pUnknownFields->pFields[i]);
        pMessage->pUnknownFields->nFields = 0;
    }
}
