struct Payload_140401B70
{
	bool bHandled;   // +0x00
};

struct Data_140401B70
{
	char pad00[0x30];
	Payload_140401B70 tPayload;   // +0x30
};

struct Message_140401B70
{
	int nType;                // +0x00
	char pad04[0xC];
	Data_140401B70* pData;    // +0x10
};

inline bool* GetHandled_140401B70(Message_140401B70* pMessage)
{
	if (pMessage && pMessage->nType == 3 && pMessage->pData)
	{
		return &pMessage->pData->tPayload.bHandled;
	}
	return nullptr;
}

int sub_0000000140401950(void* pContext, Message_140401B70* pMessage);   // 0x0000000140401950

// 0x0000000140401B70
int sub_0000000140401B70(void* pContext, Message_140401B70* pMessage, void* pReply)
{
	if (!pReply)
	{
		bool* pHandled = GetHandled_140401B70(pMessage);
		if (!pHandled || *pHandled == false)
		{
			sub_0000000140401950(pContext, pMessage);
		}
	}
	return 0;
}
