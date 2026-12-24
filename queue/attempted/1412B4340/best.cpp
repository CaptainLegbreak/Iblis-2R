struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

struct Json_1412B4340
{
    char _unk0x00[8];
};

void sub_00000001412B2580(Json_1412B4340* pJson);   // 0x00000001412B2580
void* sub_0000000140B89240(Json_1412B4340* pJson, String_1400357E0* pKey);   // 0x0000000140B89240

struct Message_1412B4340
{
    char _unk0x00[0x60];
    const char* pType;              // 0x60
    unsigned long long nTypeLength; // 0x68
    char _unk0x70[0x238 - 0x70];
    Json_1412B4340 tJson;           // 0x238
};

// Resets the message's JSON body and writes its type under "type".
// 0x00000001412B4340
void sub_00000001412B4340(Message_1412B4340* pMessage)
{
    sub_00000001412B2580(&pMessage->tJson);
    String_1400357E0 tKey;
    sub_000000014005CDB0(&tKey, "type", 4);
    sub_00000001400648B0(sub_0000000140B89240(&pMessage->tJson, &tKey), pMessage->pType, pMessage->nTypeLength);
    if (!(tKey.nCapacity & 0x8000000000000000ULL))
    {
        char* pData = tKey.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}
