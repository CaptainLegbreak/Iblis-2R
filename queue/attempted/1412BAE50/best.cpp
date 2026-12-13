// Protobuf-style Clear(): clears the repeated field at +0x18, marks the cached size, zeroes the has-bits and drops
// the unknown fields (each 16-byte entry deleted through runtime 0x140A7D770, then the count reset).
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

void sub_00000001407245B0(void* pRepeated);   // 0x00000001407245B0
struct UnknownField_1412BAE50
{
    void* p0;
    void* p8;
};
void sub_0000000140A7D770(UnknownField_1412BAE50* pField);   // 0x0000000140A7D770
struct UnknownFields_1412BAE50
{
    UnknownField_1412BAE50* pData;
    unsigned long long nCount;
};
struct Message_1412BAE50
{
    void* pVtable;   // 0x00
    UnknownFields_1412BAE50* pUnknown;   // 0x08
    unsigned int nHasBits;   // 0x10
    unsigned int unk0x14;
    void* aRepeated18[3];   // 0x18
    int nCachedSize;   // 0x30
};

inline void ClearUnknown_1412BAE50(Message_1412BAE50* pMessage, UnknownFields_1412BAE50* const& rUnknown)
{
    UnknownFields_1412BAE50* pUnknown = rUnknown;
    if (pUnknown)
    {
        for (int i = 0; i < pUnknown->nCount; ++i)
        {
            sub_0000000140A7D770(&pUnknown->pData[i]);
            pUnknown = pMessage->pUnknown;
        }
        pUnknown->nCount = 0;
    }
}

// 0x00000001412BAE50
void sub_00000001412BAE50(Message_1412BAE50* pMessage)
{
    pMessage->nCachedSize = 1;
    sub_00000001407245B0(pMessage->aRepeated18);
    memset(&pMessage->nHasBits, 0, sizeof(pMessage->nHasBits));
    UnknownFields_1412BAE50* pUnknown = pMessage->pUnknown;
    ClearUnknown_1412BAE50(pMessage, pUnknown);
}
