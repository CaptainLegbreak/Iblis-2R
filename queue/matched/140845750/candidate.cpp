struct Call_140845750
{
	void* pContext;     // +0x00
	char pad08[0x8];
	void* pCode;          // +0x10
	char pad18[0x8];
	void* pData;        // +0x20
	char pad28[0x8];
	void* pSize;          // +0x30
	char pad38[0x8];
	void* pUser;        // +0x40
	char pad48[0x8];
	void* pResult;      // +0x50
};

typedef void (*Handler_140845750)(void* pContext, void* pCode, void* pData, void* pSize, void* pUser, void* pResult);

// 0x0000000140845750
void sub_0000000140845750(Call_140845750* pCall, void* pUnused, Handler_140845750 pHandler)
{
	pHandler(pCall->pContext, pCall->pCode, pCall->pData, pCall->pSize, pCall->pUser, pCall->pResult);
}
