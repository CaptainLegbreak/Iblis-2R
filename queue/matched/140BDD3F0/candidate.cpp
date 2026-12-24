struct MessageVtbl_140BDD3F0;
extern const MessageVtbl_140BDD3F0 g_00000001416E8508;   // 0x00000001416E8508
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* p0);   // 0x00000001406B4820
void sub_0000000140A02FE0(void* p0);   // 0x0000000140A02FE0

struct Message_0000000141157160;
typedef void (*MessageFn_140BDD3F0)(Message_0000000141157160* pThis);
struct MessageVtbl_140BDD3F0
{
    void* apSlots[3];
    MessageFn_140BDD3F0 Clear;       // 0x18
};

struct Message_0000000141157160
{
    void MergeFrom(const Message_0000000141157160& from);   // 0x0000000141157160
    const MessageVtbl_140BDD3F0* pVtbl;     // 0x00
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


static __forceinline void CopyFrom(Message_0000000141157160* pThis, const Message_0000000141157160* pFrom)
{
    if (pFrom == pThis)
        return;
    pThis->pVtbl->Clear(pThis);
    pThis->MergeFrom(*(const Message_0000000141157160*)pFrom);
}

// Swaps two messages through a temporary copy.
// 0x0000000140BDD3F0
void sub_0000000140BDD3F0(Message_0000000141157160* pThis, Message_0000000141157160* pOther)
{
    Message_0000000141157160 tTemp;
    tTemp.pVtbl = &g_00000001416E8508;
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
    (&tTemp)->MergeFrom(*(const Message_0000000141157160*)pThis);
    CopyFrom(pThis, pOther);
    CopyFrom(pOther, &tTemp);
    tTemp.pVtbl = &g_00000001416E8508;
    sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(&tTemp.aRepeated));
    sub_0000000140A02FE0(&tTemp.nMetadata);
}
