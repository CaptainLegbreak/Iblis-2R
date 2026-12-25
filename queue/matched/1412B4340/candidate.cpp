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
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0

    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};

void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Map_1412B2580
{
    char _unk0x00[8];
    Map_1412B2580& operator=(const Map_1412B2580& tOther);   // 0x00000001412B2580
};


struct Map_140B89240;
struct String_140C2E2D0;
struct String_140B89240;
String_140B89240* sub_0000000140B89240(Map_140B89240* pMap, const String_140C2E2D0* pKey);   // 0x0000000140B89240
struct Message_1412B4340
{
    char _unk0x00[0x60];
    const char* pType;              // 0x60
    unsigned long long nTypeLength; // 0x68
    char _unk0x70[0x238 - 0x70];
    Map_1412B2580 tJson;            // 0x238
};

// Sets the message's JSON body and writes its type under "type".
// 0x00000001412B4340
void sub_00000001412B4340(Message_1412B4340* pMessage, const Map_1412B2580& tJson)
{
    pMessage->tJson = tJson;
    String_1400357E0 tKey;
    sub_000000014005CDB0(&tKey, "type", 4);
    reinterpret_cast<String_1400357E0*>(sub_0000000140B89240(reinterpret_cast<Map_140B89240*>(&pMessage->tJson), reinterpret_cast<const String_140C2E2D0*>(&tKey)))->assign(pMessage->pType, pMessage->nTypeLength);
    if (!(tKey.nCapacity & 0x8000000000000000ULL))
    {
        char* pData = tKey.pData;
        sub_0000000140B3AC60()->Free(pData);
    }
}
