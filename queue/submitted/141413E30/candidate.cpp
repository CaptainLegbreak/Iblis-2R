extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct InlineString141413E30
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char pBuffer[0x10];
};

struct Message_141413E30
{
    const void* pVTable;            // 0x00
    InlineString141413E30 Name;     // 0x08
    unsigned aHasBits[1];           // 0x30  cleared with memset, as protobuf does
    int nCachedSize;                // 0x34
    long long n38;                  // 0x38
    long long n40;                  // 0x40
    long long n48;                  // 0x48
    int n50;                        // 0x50
};

// Clear(): zeroes the scalar fields (0x38..0x53) when any of their has-bits is set, clears the has-bits, then empties
// the name in place.
// 0x0000000141413E30
void sub_0000000141413E30(Message_141413E30* pMessage)
{
    if (pMessage->aHasBits[0] & 0x7fu)
        memset(&pMessage->n38, 0, reinterpret_cast<char*>(&pMessage->n50) - reinterpret_cast<char*>(&pMessage->n38) + sizeof(pMessage->n50));
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    pMessage->Name.pData[0] = 0;
    pMessage->Name.nSize = 0;
}
