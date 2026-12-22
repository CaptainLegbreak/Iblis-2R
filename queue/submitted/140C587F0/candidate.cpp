extern const char g_00000001417D5930[];   // 0x00000001417D5930
struct Array_140724520;
void sub_0000000140724520(Array_140724520* p0);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

struct Message_140C587F0;
typedef void (*MessageFn_140C587F0)(Message_140C587F0* pThis);
struct MessageVtbl_140C587F0
{
    void* apSlots[3];
    MessageFn_140C587F0 Clear;       // 0x18
};

struct Message_140C587F0
{
    const MessageVtbl_140C587F0* pVtbl;     // 0x00
    unsigned long long nMetadata;           // 0x08
    unsigned long long nUnk10;              // 0x10
    unsigned long long nUnk18;              // 0x18
    unsigned long long aRepeated[2];        // 0x20
    int nUnk30;                             // 0x30
    unsigned long long nUnk38;              // 0x38
    unsigned long long nUnk40;              // 0x40
    unsigned long long nUnk48;              // 0x48
    int nUnk50;                             // 0x50
};

void sub_00000001411DB9A0(Message_140C587F0* pThis, const Message_140C587F0* pFrom);   // 0x00000001411DB9A0

static __forceinline void CopyFrom(Message_140C587F0* pThis, const Message_140C587F0* pFrom)
{
    if (pFrom == pThis)
        return;
    pThis->pVtbl->Clear(pThis);
    sub_00000001411DB9A0(pThis, pFrom);
}

// Swaps two messages through a temporary copy.
// 0x0000000140C587F0
void sub_0000000140C587F0(Message_140C587F0* pThis, Message_140C587F0* pOther)
{
    Message_140C587F0 tTemp;
    tTemp.pVtbl = reinterpret_cast<const MessageVtbl_140C587F0*>(g_00000001417D5930);
    tTemp.nMetadata = 0;
    tTemp.aRepeated[0] = 0;
    tTemp.aRepeated[1] = 0;
    tTemp.nUnk30 = 0;
    tTemp.nUnk10 = 0;
    tTemp.nUnk18 = 0;
    tTemp.nUnk50 = 0;
    tTemp.nUnk38 = 0;
    tTemp.nUnk40 = 0;
    tTemp.nUnk48 = 0;
    sub_00000001411DB9A0(&tTemp, pThis);
    CopyFrom(pThis, pOther);
    CopyFrom(pOther, &tTemp);
    tTemp.pVtbl = reinterpret_cast<const MessageVtbl_140C587F0*>(g_00000001417D5930);
    sub_0000000140724520(reinterpret_cast<Array_140724520*>(&tTemp.aRepeated));
    sub_0000000140A7CCF0(&tTemp.nMetadata);
}
