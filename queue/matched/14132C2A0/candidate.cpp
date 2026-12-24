extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct InlineString14132C2A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct Message_14132C2A0
{
    const void* pVTable;            // 0x00
    InlineString14132C2A0 Name;     // 0x08
    unsigned aHasBits[1];           // 0x30  cleared with memset, as protobuf does
    int nCachedSize;                // 0x34
    long long n38;                  // 0x38
    int n40;                        // 0x40
};

// Clear(): zeroes the scalar fields (0x38..0x43) and the has-bits, then empties the name in place.
// 0x000000014132C2A0
void sub_000000014132C2A0(Message_14132C2A0* pMessage)
{
    memset(&pMessage->n38, 0, reinterpret_cast<char*>(&pMessage->n40) - reinterpret_cast<char*>(&pMessage->n38) + sizeof(pMessage->n40));
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    pMessage->Name.pData[0] = 0;
    pMessage->Name.nSize = 0;
}
