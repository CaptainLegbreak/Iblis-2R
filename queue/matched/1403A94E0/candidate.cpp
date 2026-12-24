struct Payload_1403A94E0
{
	bool bHandled;   // +0x00
};

struct Data_1403A94E0
{
	char pad00[0x30];
	Payload_1403A94E0 tPayload;   // +0x30
};

struct Message_1403A94E0
{
	int nType;                // +0x00
	char pad04[0xC];
	Data_1403A94E0* pData;    // +0x10
};

inline bool* GetHandled_1403A94E0(Message_1403A94E0* pMessage)
{
	if (pMessage && pMessage->nType == 3 && pMessage->pData)
	{
		return &pMessage->pData->tPayload.bHandled;
	}
	return nullptr;
}

int sub_00000001403A92C0(void* pContext, Message_1403A94E0* pMessage);   // 0x00000001403A92C0

// 0x00000001403A94E0
int sub_00000001403A94E0(void* pContext, Message_1403A94E0* pMessage, void* pReply)
{
	if (!pReply)
	{
		bool* pHandled = GetHandled_1403A94E0(pMessage);
		if (!pHandled || *pHandled == false)
		{
			sub_00000001403A92C0(pContext, pMessage);
		}
	}
	return 0;
}
