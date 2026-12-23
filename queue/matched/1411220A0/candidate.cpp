// Builds a temporary key message, adds an entry to the map, copies the old value into it and forwards the message.

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Message_0000000141175800
{
    void** pVtbl;                           // 0x00
    unsigned char internal_metadata[8];     // 0x08
    unsigned int has_bits;                  // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                               // 0x18

    void MergeFrom(const Message_0000000141175800& from);   // 0x0000000141175800
};

struct Message_0000000141204150;
struct Vtbl_141122570
{
    void* aSlots[3];
    void (*pSlot18)(Message_0000000141204150*);    // 0x18
};
struct Message_0000000141204150
{
    void MergeFrom(const Message_0000000141204150& from);   // 0x0000000141204150
    Vtbl_141122570* pVtbl;                  // 0x00
};
struct RepeatedPtrField_141122570
{
    char pad[0x14];
};

struct MessageA_1411220A0
{
    char pad00[0x18];
    Message_0000000141175800* pSource18;    // 0x18
};
struct Deletable_0000000141202AD0
{
    char pad00[0x18];
    Message_0000000141175800* pSource18;    // 0x18
    MessageA_1411220A0* pMsg20;             // 0x20
};
struct Input_1411220A0
{
    char pad00[0x20];
    MessageA_1411220A0* pField20;           // 0x20
};
struct Map_141145E00
{
    char pad[0x20];
};
struct Context_1411220A0
{
    char pad00[0x50];
    char tForward50[1];                     // 0x50
    char pad51[0x230 - 0x51];
    Map_141145E00* pMap230;                 // 0x230
};

extern void* g_00000001417CBD98[];          // 0x00000001417CBD98
extern Deletable_0000000141202AD0* WhisperNotification_default_instance_;   // 0x0000000141E0FE10
// iblis: differs local holder view of the default instance pointer
extern Deletable_0000000141202AD0* Whisper_default_instance_;   // 0x0000000141E0FE40
// iblis: differs local holder view of the default instance pointer
void sub_00000001410EC550(char* pThis, void* pMsg);   // 0x00000001410EC550
// iblis: differs local call site passes only the two used arguments
RepeatedPtrField_141122570* sub_0000000141145E00(Map_141145E00* pMap, const Message_0000000141175800* pKey);   // 0x0000000141145E00
Message_0000000141204150* sub_0000000141122570(RepeatedPtrField_141122570* pField);   // 0x0000000141122570
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

__forceinline MessageA_1411220A0& SubA_1411220A0(Input_1411220A0* pMsg)
{
    MessageA_1411220A0* pA = pMsg->pField20;
    if (!pA)
        pA = WhisperNotification_default_instance_->pMsg20;
    return *pA;
}
__forceinline Message_0000000141175800& Source_1411220A0(MessageA_1411220A0* pA)
{
    Message_0000000141175800* pSource = pA->pSource18;
    if (!pSource)
        pSource = Whisper_default_instance_->pSource18;
    return *pSource;
}

// 0x00000001411220A0
void sub_00000001411220A0(Context_1411220A0* pThis, Input_1411220A0* pMsg)
{
    Message_0000000141175800& tSource = Source_1411220A0(&SubA_1411220A0(pMsg));
    Message_0000000141175800 tKey;
    tKey.pVtbl = g_00000001417CBD98;
    memset(tKey.internal_metadata, 0, sizeof(tKey.internal_metadata));
    tKey.nCachedSize = 0;
    tKey.f_18 = 0;
    memset(&tKey.has_bits, 0, sizeof(tKey.has_bits));
    tKey.MergeFrom(tSource);

    void* pCurrent = pMsg->pField20;
    if (!pCurrent)
        pCurrent = WhisperNotification_default_instance_->pMsg20;

    RepeatedPtrField_141122570* pField = sub_0000000141145E00(pThis->pMap230, &tKey);
    Message_0000000141204150* pEntry = sub_0000000141122570(pField);
    if (pCurrent != pEntry)
    {
        pEntry->pVtbl->pSlot18(pEntry);
        pEntry->MergeFrom(*(const Message_0000000141204150*)pCurrent);
    }

    sub_00000001410EC550(pThis->tForward50, pMsg);

    tKey.pVtbl = g_00000001417CBD98;
    sub_0000000140A7CCF0(tKey.internal_metadata);
}
