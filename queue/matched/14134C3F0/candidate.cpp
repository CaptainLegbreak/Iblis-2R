extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// Small string with a 16-byte inline buffer; the top bit of nCapacity marks inline storage.
struct ProtoString_14132B2C0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[0x10];                 // 0x18
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Message_14134C3F0
{
    const void* pVTable;            // 0x00
    ProtoString_14132B2C0 Name;     // 0x08
    unsigned aHasBits[1];           // 0x30  cleared with memset, as protobuf does
    int nCachedSize;                // 0x34
    ProtoString_14132B2C0* pText;   // 0x38  the shared empty string until set
};

// Clear(): empties the text at 0x38 when it is set and not the shared default, clears the has-bits, then empties the
// name in place.
// 0x000000014134C3F0
void sub_000000014134C3F0(Message_14134C3F0* pMessage)
{
    if (pMessage->aHasBits[0] & 1)
    {
        ProtoString_14132B2C0* pText = pMessage->pText;
        if (pText != g_0000000141CFBD30)
        {
            pText->pData[0] = 0;
            pText->nSize = 0;
        }
    }
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    pMessage->Name.pData[0] = 0;
    pMessage->Name.nSize = 0;
}
