struct Stream_1413BBA20;

void sub_0000000140A6BA30(void* pTarget, int nValue);   // 0x0000000140A6BA30
void sub_0000000140A6BC10(void* pTarget, unsigned long long nValue);   // 0x0000000140A6BC10
void sub_0000000140A6B840(void* pTarget, void* pData, int nSize);   // 0x0000000140A6B840

struct Message_1413BBA20
{
    char pad_0000[0x8];             // 0x00
    void* pUnknown;                 // 0x08
    int nUnknownSize;               // 0x10
    char pad_0014[0x1C];            // 0x14
    unsigned int nHasBits;          // 0x30
    char pad_0034[0x4];             // 0x34
    void* pField1;                  // 0x38
};

// 0x00000001413BBA20
void sub_00000001413BBA20(Message_1413BBA20* pMessage, Stream_1413BBA20* pStream)
{
    if (pMessage->nHasBits & 1)
    {
        void* pField1 = pMessage->pField1;
        sub_0000000140A6BA30(pStream, 8);
        sub_0000000140A6BC10(pStream, reinterpret_cast<unsigned __int64>(pField1));
    }
    sub_0000000140A6B840(pStream, pMessage->pUnknown, pMessage->nUnknownSize);
}
