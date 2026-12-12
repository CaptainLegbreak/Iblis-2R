// Queues a message of kind 0x800A carrying the two given values, with no index.
struct sub_0000000140A35860_Pair
{
    void* pFirst;    // +0x00
    void* pSecond;   // +0x08
};

struct sub_0000000140A35860_Key
{
    unsigned short nKind;   // +0x00
    unsigned char nFlags;   // +0x02
    int nIndex;             // +0x04
};

struct sub_0000000140A35860_Message
{
    sub_0000000140A35860_Pair tPair;   // +0x00
    sub_0000000140A35860_Key tKey;     // +0x10
};

struct sub_0000000140A35860_Owner
{
    char unk0x00[0x38];
    char aQueue[0x08];   // +0x38
};

void sub_0000000140A60560(void* pQueue, sub_0000000140A35860_Message tMessage);   // 0x0000000140A60560

// 0x0000000140A35860
void sub_0000000140A35860(sub_0000000140A35860_Owner* pThis, void* pFirst, void* pSecond)
{
    sub_0000000140A35860_Message tMessage = { { pFirst, pSecond }, { 0x800A, 0x80, -1 } };
    sub_0000000140A60560(pThis->aQueue, tMessage);
}
