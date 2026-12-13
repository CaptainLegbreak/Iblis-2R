// Protobuf message Clear(): resets the scalar fields when any of the first five has-bits is set, clears the has-bits
// and empties the unknown-field list (each 16-byte field deleted through the runtime).
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct UnknownField_14117AAC0
{
    unsigned long long aData[2];
};
struct UnknownFields_14117AAC0
{
    UnknownField_14117AAC0* pFields;
    unsigned long long nFields;                 // 0x08
};

void sub_0000000140A7D770(UnknownField_14117AAC0* pField);   // 0x0000000140A7D770

struct Message_14117AAC0
{
    void* pVtbl;
    UnknownFields_14117AAC0* pUnknownFields;    // 0x08
    unsigned int aHasBits[1];                   // 0x10
    char aUnk14[0x4];
    int nValue;                                 // 0x18
    bool bFlag;                                 // 0x1C
};

// 0x000000014117AAC0
void sub_000000014117AAC0(Message_14117AAC0* pMessage)
{
    if (pMessage->aHasBits[0] & 0x1F)
    {
        // protobuf's ZR_(nValue, bFlag)
        memset(&pMessage->nValue, 0, reinterpret_cast<char*>(&pMessage->bFlag) - reinterpret_cast<char*>(&pMessage->nValue) + sizeof(pMessage->bFlag));
    }
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    if (pMessage->pUnknownFields)
    {
        for (int i = 0; i < pMessage->pUnknownFields->nFields; ++i)
            sub_0000000140A7D770(&pMessage->pUnknownFields->pFields[i]);
        pMessage->pUnknownFields->nFields = 0;
    }
}
