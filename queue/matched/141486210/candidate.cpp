#include <cstring>

struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Child_141484E70
{
    void* pVtbl;                            // 0x00
    char* pUnknownData;                     // 0x08
    unsigned long long nUnknownSize;        // 0x10
    char unk0x18[0x30 - 0x18];
    unsigned int nHasBits;                  // 0x30
    char unk0x34[4];
    unsigned long long n38;                 // 0x38
    ProtoString_14132B2C0* pString40;       // 0x40
    int n48;                                // 0x48
};

struct Message_141484E70
{
    void* pVtbl;                            // 0x00
    char* pUnknownData;                     // 0x08
    unsigned long long nUnknownSize;        // 0x10
    char unk0x18[0x30 - 0x18];
    unsigned int nHasBits;                  // 0x30
    char unk0x34[4];
    ProtoString_14132B2C0* pString38;       // 0x38
    ProtoString_14132B2C0* pString40;       // 0x40
    Child_141484E70* pChild;                // 0x48
};

__forceinline void ClearString_141484E70(ProtoString_14132B2C0* pString, ProtoString_14132B2C0* pEmpty)
{
    if (pString != pEmpty)
    {
        pString->pData[0] = 0;
        pString->nSize = 0;
    }
}

__forceinline void ClearChild_141484E70(Child_141484E70* pChild, ProtoString_14132B2C0* pEmpty)
{
    if (pChild->nHasBits & 0xF)
    {
        memset(&pChild->n38, 0, sizeof(pChild->n38));
        pChild->n48 = 0;
        if (static_cast<unsigned char>(pChild->nHasBits >> 3) & 1)
            ClearString_141484E70(pChild->pString40, pEmpty);
    }
    memset(&pChild->nHasBits, 0, sizeof(pChild->nHasBits));
    pChild->pUnknownData[0] = 0;
    pChild->nUnknownSize = 0;
}

__forceinline void ClearMessage_141484E70(Message_141484E70* pMessage, ProtoString_14132B2C0* pEmpty)
{
    if (pMessage->nHasBits & 7)
    {
        if (pMessage->nHasBits & 1)
            ClearString_141484E70(pMessage->pString38, pEmpty);
        if (static_cast<unsigned char>(pMessage->nHasBits >> 1) & 1)
            ClearString_141484E70(pMessage->pString40, pEmpty);
        if (static_cast<unsigned char>(pMessage->nHasBits >> 2) & 1)
        {
            Child_141484E70* pChild = pMessage->pChild;
            if (pChild)
                ClearChild_141484E70(pChild, pEmpty);
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}

struct Message_141486210
{
    void* pVtbl;                            // 0x00
    char* pUnknownData;                     // 0x08
    unsigned long long nUnknownSize;        // 0x10
    char unk0x18[0x30 - 0x18];
    unsigned int nHasBits;                  // 0x30
    char unk0x34[4];
    ProtoString_14132B2C0* pString38;       // 0x38
    ProtoString_14132B2C0* pString40;       // 0x40
    ProtoString_14132B2C0* pString48;       // 0x48
    Child_141484E70* pChild50;              // 0x50
    Message_141484E70* pChild58;            // 0x58
};

// The message's Clear: its three strings and its two child messages (cleared inline), then the has bits and unknown fields.
// 0x0000000141486210
void sub_0000000141486210(Message_141486210* pMessage)
{
    if (pMessage->nHasBits & 0x1F)
    {
        ProtoString_14132B2C0* pEmpty = g_0000000141CFBD30;
        if (pMessage->nHasBits & 1)
            ClearString_141484E70(pMessage->pString38, pEmpty);
        if (static_cast<unsigned char>(pMessage->nHasBits >> 1) & 1)
            ClearString_141484E70(pMessage->pString40, pEmpty);
        if (static_cast<unsigned char>(pMessage->nHasBits >> 2) & 1)
            ClearString_141484E70(pMessage->pString48, pEmpty);
        if (static_cast<unsigned char>(pMessage->nHasBits >> 3) & 1)
        {
            Child_141484E70* pChild = pMessage->pChild50;
            if (pChild)
                ClearChild_141484E70(pChild, pEmpty);
        }
        if (static_cast<unsigned char>(pMessage->nHasBits >> 4) & 1)
        {
            Message_141484E70* pChild = pMessage->pChild58;
            if (pChild)
                ClearMessage_141484E70(pChild, pEmpty);
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}
