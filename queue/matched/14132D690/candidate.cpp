struct Stream_14132D690;

void sub_00000001409F1D20(void* pTarget, int nValue);   // 0x00000001409F1D20
void sub_00000001409F1F00(void* pTarget, unsigned long long nValue);   // 0x00000001409F1F00
void sub_00000001409F1B30(void* pTarget, void* pData, int nSize);   // 0x00000001409F1B30

struct Message_14132D690
{
    char pad_0000[0x8];             // 0x00
    void* pUnknown;                 // 0x08
    int nUnknownSize;               // 0x10
    char pad_0014[0x1C];            // 0x14
    unsigned int nHasBits;          // 0x30
    char pad_0034[0x4];             // 0x34
    void* pField1;                  // 0x38
};

// 0x000000014132D690
void sub_000000014132D690(Message_14132D690* pMessage, Stream_14132D690* pStream)
{
    if (pMessage->nHasBits & 1)
    {
        void* pField1 = pMessage->pField1;
        sub_00000001409F1D20(pStream, 8);
        sub_00000001409F1F00(pStream, reinterpret_cast<unsigned __int64>(pField1));
    }
    sub_00000001409F1B30(pStream, pMessage->pUnknown, pMessage->nUnknownSize);
}
