#include <cstring>

struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
};
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Child_1415134B0
{
    void* pVtbl;                            // 0x00
    char* pUnknownData;                     // 0x08
    unsigned long long nUnknownSize;        // 0x10
    char unk0x18[0x30 - 0x18];
    unsigned int nHasBits;                  // 0x30
    char unk0x34[4];
    unsigned long long n38;                 // 0x38
    ProtoString_1413B9650* pString40;       // 0x40
    int n48;                                // 0x48
};

struct Message_1415134B0
{
    void* pVtbl;                            // 0x00
    char* pUnknownData;                     // 0x08
    unsigned long long nUnknownSize;        // 0x10
    char unk0x18[0x30 - 0x18];
    unsigned int nHasBits;                  // 0x30
    char unk0x34[4];
    ProtoString_1413B9650* pString38;       // 0x38
    ProtoString_1413B9650* pString40;       // 0x40
    Child_1415134B0* pChild;                // 0x48
};

__forceinline void ClearString_1415134B0(ProtoString_1413B9650* pString, ProtoString_1413B9650* pEmpty)
{
    if (pString != pEmpty)
    {
        pString->pData[0] = 0;
        pString->nSize = 0;
    }
}

__forceinline void ClearChild_1415134B0(Child_1415134B0* pChild, ProtoString_1413B9650* pEmpty)
{
    if (pChild->nHasBits & 0xF)
    {
        memset(&pChild->n38, 0, sizeof(pChild->n38));
        pChild->n48 = 0;
        if (static_cast<unsigned char>(pChild->nHasBits >> 3) & 1)
            ClearString_1415134B0(pChild->pString40, pEmpty);
    }
    memset(&pChild->nHasBits, 0, sizeof(pChild->nHasBits));
    pChild->pUnknownData[0] = 0;
    pChild->nUnknownSize = 0;
}

__forceinline void ClearMessage_1415134B0(Message_1415134B0* pMessage, ProtoString_1413B9650* pEmpty)
{
    if (pMessage->nHasBits & 7)
    {
        if (pMessage->nHasBits & 1)
            ClearString_1415134B0(pMessage->pString38, pEmpty);
        if (static_cast<unsigned char>(pMessage->nHasBits >> 1) & 1)
            ClearString_1415134B0(pMessage->pString40, pEmpty);
        if (static_cast<unsigned char>(pMessage->nHasBits >> 2) & 1)
        {
            Child_1415134B0* pChild = pMessage->pChild;
            if (pChild)
                ClearChild_1415134B0(pChild, pEmpty);
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}

struct Message_141514850
{
    void* pVtbl;                            // 0x00
    char* pUnknownData;                     // 0x08
    unsigned long long nUnknownSize;        // 0x10
    char unk0x18[0x30 - 0x18];
    unsigned int nHasBits;                  // 0x30
    char unk0x34[4];
    ProtoString_1413B9650* pString38;       // 0x38
    ProtoString_1413B9650* pString40;       // 0x40
    ProtoString_1413B9650* pString48;       // 0x48
    Child_1415134B0* pChild50;              // 0x50
    Message_1415134B0* pChild58;            // 0x58
};

// The message's Clear: its three strings and its two child messages (cleared inline), then the has bits and unknown fields.
// 0x0000000141514850
void sub_0000000141514850(Message_141514850* pMessage)
{
    if (pMessage->nHasBits & 0x1F)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (pMessage->nHasBits & 1)
            ClearString_1415134B0(pMessage->pString38, pEmpty);
        if (static_cast<unsigned char>(pMessage->nHasBits >> 1) & 1)
            ClearString_1415134B0(pMessage->pString40, pEmpty);
        if (static_cast<unsigned char>(pMessage->nHasBits >> 2) & 1)
            ClearString_1415134B0(pMessage->pString48, pEmpty);
        if (static_cast<unsigned char>(pMessage->nHasBits >> 3) & 1)
        {
            Child_1415134B0* pChild = pMessage->pChild50;
            if (pChild)
                ClearChild_1415134B0(pChild, pEmpty);
        }
        if (static_cast<unsigned char>(pMessage->nHasBits >> 4) & 1)
        {
            Message_1415134B0* pChild = pMessage->pChild58;
            if (pChild)
                ClearMessage_1415134B0(pChild, pEmpty);
        }
    }
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    pMessage->pUnknownData[0] = 0;
    pMessage->nUnknownSize = 0;
}
