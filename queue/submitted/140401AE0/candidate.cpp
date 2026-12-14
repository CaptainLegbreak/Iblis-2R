// Runs sub_0000000140401950 for a message that is not marked handled and whose value (rounded up in units of 40)
// is at most 100, then passes the message on to sub_00000001403F17D0.
extern "C" float __cdecl ceilf(float fValue);   // 0x00000001415A72F8

struct Payload_140401B70
{
    bool bHandled;   // +0x00
};

struct Data_140401B70
{
    char pad00[0x14];
    float fValue;                 // +0x14
    char pad18[0x30 - 0x18];
    Payload_140401B70 tPayload;   // +0x30
};

struct Message_140401B70
{
    int nType;                // +0x00
    char pad04[0xC];
    Data_140401B70* pData;    // +0x10
};

inline int GetValue_140401AE0(Message_140401B70* pMessage)
{
    if (pMessage && pMessage->nType == 3)
    {
        if (!pMessage->pData)
            return 0;
        return (int)ceilf(pMessage->pData->fValue / 40.0f);
    }
    return 0;
}

inline bool* GetHandled_140401AE0(Message_140401B70* pMessage)
{
    if (pMessage && pMessage->nType == 3 && pMessage->pData)
        return &pMessage->pData->tPayload.bHandled;
    return nullptr;
}

int sub_0000000140401950(void* pContext, Message_140401B70* pMessage);   // 0x0000000140401950
void sub_00000001403F17D0(void* pContext, Message_140401B70* pMessage);   // 0x00000001403F17D0
// iblis: differs the original tail-jumps with the context and message still in rcx and rdx

// 0x0000000140401AE0
void sub_0000000140401AE0(void* pContext, Message_140401B70* pMessage)
{
    int nValue = GetValue_140401AE0(pMessage);
    bool* pHandled = GetHandled_140401AE0(pMessage);
    if ((!pHandled || !*pHandled) && nValue <= 100)
        sub_0000000140401950(pContext, pMessage);
    sub_00000001403F17D0(pContext, pMessage);
}
