extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct InlineString14132D500
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct Message_14132D500
{
    const void* pVTable;            // 0x00
    InlineString14132D500 Name;     // 0x08
    unsigned aHasBits[1];           // 0x30  cleared with memset, as protobuf does
    int nCachedSize;                // 0x34
    long long n38;                  // 0x38
};

// Clear(): zeroes the field at 0x38 and the has-bits, then empties the name in place.
// 0x000000014132D500
void sub_000000014132D500(Message_14132D500* pMessage)
{
    pMessage->n38 = 0;
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    pMessage->Name.pData[0] = 0;
    pMessage->Name.nSize = 0;
}
