extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// Small string with a 16-byte inline buffer; the top bit of nCapacity marks inline storage.
struct ProtoString_1413B9650
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity;       // 0x10
    char aInline[0x10];                 // 0x18
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Message_1413DAD70
{
    const void* pVTable;            // 0x00
    ProtoString_1413B9650 Name;     // 0x08
    unsigned aHasBits[1];           // 0x30  cleared with memset, as protobuf does
    int nCachedSize;                // 0x34
    ProtoString_1413B9650* pText;   // 0x38  the shared empty string until set
};

// Clear(): empties the text at 0x38 when it is set and not the shared default, clears the has-bits, then empties the
// name in place.
// 0x00000001413DAD70
void sub_00000001413DAD70(Message_1413DAD70* pMessage)
{
    if (pMessage->aHasBits[0] & 1)
    {
        ProtoString_1413B9650* pText = pMessage->pText;
        if (pText != g_0000000141DEAF58)
        {
            pText->pData[0] = 0;
            pText->nSize = 0;
        }
    }
    memset(pMessage->aHasBits, 0, sizeof(pMessage->aHasBits));
    pMessage->Name.pData[0] = 0;
    pMessage->Name.nSize = 0;
}
