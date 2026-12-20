// zlib deflateEnd: checks the stream and its state, frees the compressor buffers and the state, and reports whether it was still busy.

struct Stream_140BDAA50;

struct DeflateState_140BDAA50
{
	Stream_140BDAA50* pStream;      // 0x00
	int nStatus;                    // 0x08
	char unk0x0C[0x04];
	unsigned char* pPendingBuf;     // 0x10
	char unk0x18[0x38];
	unsigned char* pWindow;         // 0x50
	char unk0x58[0x08];
	unsigned short* pPrev;          // 0x60
	unsigned short* pHead;          // 0x68
};

typedef void* (*AllocFunc_140BDAA50)(void* pOpaque, unsigned int nItems, unsigned int nSize);
typedef void (*FreeFunc_140BDAA50)(void* pOpaque, void* pAddress);

struct Stream_140BDAA50
{
	unsigned char* pNextIn;         // 0x00
	unsigned int nAvailIn;          // 0x08
	unsigned int nTotalIn;          // 0x0C
	unsigned char* pNextOut;        // 0x10
	unsigned int nAvailOut;         // 0x18
	unsigned int nTotalOut;         // 0x1C
	char* pMsg;                     // 0x20
	DeflateState_140BDAA50* pState; // 0x28
	AllocFunc_140BDAA50 pfnAlloc;   // 0x30
	FreeFunc_140BDAA50 pfnFree;     // 0x38
	void* pOpaque;                  // 0x40
};

enum
{
	INIT_STATE = 42,
	GZIP_STATE = 57,
	EXTRA_STATE = 69,
	NAME_STATE = 73,
	COMMENT_STATE = 91,
	HCRC_STATE = 103,
	BUSY_STATE = 113,
	FINISH_STATE = 666,
};

static int DeflateStateCheck(Stream_140BDAA50* pStream)
{
	DeflateState_140BDAA50* pState;
	if (pStream == 0 || pStream->pfnAlloc == 0 || pStream->pfnFree == 0)
		return 1;
	pState = pStream->pState;
	if (pState == 0 || pState->pStream != pStream ||
		(pState->nStatus != INIT_STATE &&
		 pState->nStatus != GZIP_STATE &&
		 pState->nStatus != EXTRA_STATE &&
		 pState->nStatus != NAME_STATE &&
		 pState->nStatus != COMMENT_STATE &&
		 pState->nStatus != HCRC_STATE &&
		 pState->nStatus != BUSY_STATE &&
		 pState->nStatus != FINISH_STATE))
		return 1;
	return 0;
}

// 0x0000000140BDAA50
int sub_0000000140BDAA50(Stream_140BDAA50* pStream)
{
	int nStatus;

	if (DeflateStateCheck(pStream))
		return -2;

	nStatus = pStream->pState->nStatus;

	if (pStream->pState->pPendingBuf)
		pStream->pfnFree(pStream->pOpaque, pStream->pState->pPendingBuf);
	if (pStream->pState->pHead)
		pStream->pfnFree(pStream->pOpaque, pStream->pState->pHead);
	if (pStream->pState->pPrev)
		pStream->pfnFree(pStream->pOpaque, pStream->pState->pPrev);
	if (pStream->pState->pWindow)
		pStream->pfnFree(pStream->pOpaque, pStream->pState->pWindow);

	pStream->pfnFree(pStream->pOpaque, pStream->pState);
	pStream->pState = 0;

	return nStatus == BUSY_STATE ? -3 : 0;
}
