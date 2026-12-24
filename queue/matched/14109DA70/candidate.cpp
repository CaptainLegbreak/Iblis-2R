// Builds a temporary key message, adds an entry to the map, copies the old value into it and forwards the message.

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Message_00000001410F1350
{
    void** pVtbl;                           // 0x00
    unsigned char internal_metadata[8];     // 0x08
    unsigned int has_bits;                  // 0x10
    int nCachedSize;                        // 0x14
    int f_18;                               // 0x18

    void MergeFrom(const Message_00000001410F1350& from);   // 0x00000001410F1350
};

struct Message_14109DE40;
struct Vtbl_14109DE40
{
    void* aSlots[3];
    void (*pSlot18)(Message_14109DE40*);    // 0x18
};
struct Message_14109DE40
{
    void MergeFrom(const Message_14109DE40& from);   // 0x000000014117F910
    Vtbl_14109DE40* pVtbl;                  // 0x00
};
struct RepeatedPtrField_14109DE40
{
    char pad[0x14];
};

struct MessageA_14109DA70
{
    char pad00[0x20];
    Message_00000001410F1350* pSource20;    // 0x20
};
struct Deletable_000000014117E290
{
    char pad00[0x20];
    void* p20;                              // 0x20
};
struct Input_14109DA70
{
    char pad00[0x20];
    MessageA_14109DA70* pField20;           // 0x20
};
struct Map_1410C17C0
{
    char pad[0x20];
};
struct Context_14109DA70
{
    char pad00[0xA0];
    char tForwardA0[1];                     // 0xA0
    char padA1[0x230 - 0xA1];
    Map_1410C17C0* pMap230;                 // 0x230
};

extern void* g_00000001416DE3E8[];          // 0x00000001416DE3E8
extern Deletable_000000014117E290* WhisperEchoNotification_default_instance_;   // 0x0000000141D20BF0
extern Deletable_000000014117E290* Whisper_default_instance_;   // 0x0000000141D20C18
void sub_0000000141068270(char* pThis, void* pMsg);   // 0x0000000141068270
// iblis: differs local call site passes only the two used arguments
RepeatedPtrField_14109DE40* sub_00000001410C17C0(Map_1410C17C0* pMap, const Message_00000001410F1350* pKey);   // 0x00000001410C17C0
Message_14109DE40* sub_000000014109DE40(RepeatedPtrField_14109DE40* pField);   // 0x000000014109DE40
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

__forceinline MessageA_14109DA70& SubA_14109DA70(Input_14109DA70* pMsg)
{
    MessageA_14109DA70* pA = pMsg->pField20;
    if (!pA)
        pA = (MessageA_14109DA70*)WhisperEchoNotification_default_instance_->p20;
    return *pA;
}
__forceinline Message_00000001410F1350& Source_14109DA70(MessageA_14109DA70* pA)
{
    Message_00000001410F1350* pSource = pA->pSource20;
    if (!pSource)
        pSource = (Message_00000001410F1350*)Whisper_default_instance_->p20;
    return *pSource;
}

// 0x000000014109DA70
void sub_000000014109DA70(Context_14109DA70* pThis, Input_14109DA70* pMsg)
{
    Message_00000001410F1350& tSource = Source_14109DA70(&SubA_14109DA70(pMsg));
    Message_00000001410F1350 tKey;
    tKey.pVtbl = g_00000001416DE3E8;
    memset(tKey.internal_metadata, 0, sizeof(tKey.internal_metadata));
    tKey.nCachedSize = 0;
    tKey.f_18 = 0;
    memset(&tKey.has_bits, 0, sizeof(tKey.has_bits));
    tKey.MergeFrom(tSource);

    void* pCurrent = pMsg->pField20;
    if (!pCurrent)
        pCurrent = WhisperEchoNotification_default_instance_->p20;

    RepeatedPtrField_14109DE40* pField = sub_00000001410C17C0(pThis->pMap230, &tKey);
    Message_14109DE40* pEntry = sub_000000014109DE40(pField);
    if (pCurrent != pEntry)
    {
        pEntry->pVtbl->pSlot18(pEntry);
        pEntry->MergeFrom(*(const Message_14109DE40*)pCurrent);
    }

    sub_0000000141068270(pThis->tForwardA0, pMsg);

    tKey.pVtbl = g_00000001416DE3E8;
    sub_0000000140A02FE0(tKey.internal_metadata);
}
