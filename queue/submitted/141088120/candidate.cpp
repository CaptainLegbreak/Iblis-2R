struct Call_141088120
{
	void* pContext;     // +0x00
	char pad08[0x8];
	int nCode;          // +0x10
	char pad14[0xC];
	void* pData;        // +0x20
	char pad28[0x8];
	int nSize;          // +0x30
	char pad34[0xC];
	void* pUser;        // +0x40
	char pad48[0x8];
	void* pResult;      // +0x50
};

typedef void (*Handler_141088120)(void* pContext, int nCode, void* pData, int nSize, void* pUser, void* pResult);

// 0x0000000141088120
void sub_0000000141088120(Call_141088120* pCall, void* pUnused, Handler_141088120 pHandler)
{
	pHandler(pCall->pContext, pCall->nCode, pCall->pData, pCall->nSize, pCall->pUser, pCall->pResult);
}
