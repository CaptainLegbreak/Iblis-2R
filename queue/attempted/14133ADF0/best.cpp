struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

struct Json_14133ADF0
{
    char _unk0x00[8];
};

void sub_0000000141339030(Json_14133ADF0* pJson);   // 0x0000000141339030
void* sub_0000000140C03CC0(Json_14133ADF0* pJson, String_140035890* pKey);   // 0x0000000140C03CC0

struct Message_14133ADF0
{
    char _unk0x00[0x60];
    const char* pType;              // 0x60
    unsigned long long nTypeLength; // 0x68
    char _unk0x70[0x238 - 0x70];
    Json_14133ADF0 tJson;           // 0x238
};

// Resets the message's JSON body and writes its type under "type".
// 0x000000014133ADF0
void sub_000000014133ADF0(Message_14133ADF0* pMessage)
{
    sub_0000000141339030(&pMessage->tJson);
    String_140035890 tKey;
    sub_000000014005CDA0(&tKey, "type", 4);
    sub_0000000140069E00(sub_0000000140C03CC0(&pMessage->tJson, &tKey), pMessage->pType, pMessage->nTypeLength);
    if (!(tKey.nCapacity & 0x8000000000000000ULL))
    {
        char* pData = tKey.pData;
        sub_0000000140BB4BD0()->Free(pData);
    }
}
