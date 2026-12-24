// Runs sub_00000001403A92C0 for a message that is not marked handled and whose value (rounded up in units of 40)
// is at most 100, then passes the message on to sub_0000000140399200.
extern "C" float __cdecl ceilf(float fValue);   // 0x0000000141518C38

struct Payload_1403A94E0
{
    bool bHandled;   // +0x00
};

struct Data_1403A94E0
{
    char pad00[0x14];
    float fValue;                 // +0x14
    char pad18[0x30 - 0x18];
    Payload_1403A94E0 tPayload;   // +0x30
};

struct Message_1403A94E0
{
    int nType;                // +0x00
    char pad04[0xC];
    Data_1403A94E0* pData;    // +0x10
};

inline int GetValue_1403A9450(Message_1403A94E0* pMessage)
{
    if (pMessage && pMessage->nType == 3)
    {
        if (!pMessage->pData)
            return 0;
        return (int)ceilf(pMessage->pData->fValue / 40.0f);
    }
    return 0;
}

inline bool* GetHandled_1403A9450(Message_1403A94E0* pMessage)
{
    if (pMessage && pMessage->nType == 3 && pMessage->pData)
        return &pMessage->pData->tPayload.bHandled;
    return nullptr;
}

int sub_00000001403A92C0(void* pContext, Message_1403A94E0* pMessage);   // 0x00000001403A92C0
void sub_0000000140399200(void* pContext, Message_1403A94E0* pMessage);   // 0x0000000140399200
// iblis: differs the original tail-jumps with the context and message still in rcx and rdx

// 0x00000001403A9450
void sub_00000001403A9450(void* pContext, Message_1403A94E0* pMessage)
{
    int nValue = GetValue_1403A9450(pMessage);
    bool* pHandled = GetHandled_1403A9450(pMessage);
    if ((!pHandled || !*pHandled) && nValue <= 100)
        sub_00000001403A92C0(pContext, pMessage);
    sub_0000000140399200(pContext, pMessage);
}
