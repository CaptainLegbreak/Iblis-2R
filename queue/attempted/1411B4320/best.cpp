// Protobuf message Clear(): clears the pointer at +0x30 and the member at +0x18 (0x1407245B0), then the
// has-bits and empties the unknown-field list (each 16-byte field deleted through the runtime).
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_1411B4320
{
    unsigned long long aData[2];
};
struct UnknownFields_1411B4320
{
    UnknownField_1411B4320* pFields;
    unsigned long long nFields;                 // 0x08
};

void sub_0000000140A7D770(UnknownField_1411B4320* pField);   // 0x0000000140A7D770
void sub_00000001407245B0(void* pMember);   // 0x00000001407245B0

struct Message_1411B4320
{
    void* pVtbl;
    UnknownFields_1411B4320* pUnknownFields;    // 0x08
    unsigned int aHasBits[1];                   // 0x10
    char aUnk14[0x4];
    char aMember[0x18];                         // 0x18
    void* pCleared;                             // 0x30
};

// 0x00000001411B4320
void sub_00000001411B4320(Message_1411B4320* pMessage)
{
    pMessage->pCleared = nullptr;
    sub_00000001407245B0(pMessage->aMember);
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    if (pMessage->pUnknownFields)
    {
        for (int i = 0; i < pMessage->pUnknownFields->nFields; ++i)
            sub_0000000140A7D770(&pMessage->pUnknownFields->pFields[i]);
        pMessage->pUnknownFields->nFields = 0;
    }
}
