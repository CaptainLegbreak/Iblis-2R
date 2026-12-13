// zlib's flush_pending (deflate.c), with the z_stream and deflate_state fields it touches.
extern "C" void* memcpy(void* pDestination, const void* pSource, unsigned long long nSize);

struct DeflateState_140BDA050
{
	void* pStream;                  // 0x00
	int nStatus;                    // 0x08
	char unk0x0C[0x04];
	unsigned char* pPendingBuf;     // 0x10
	unsigned int nPendingBufSize;   // 0x18
	char unk0x1C[0x04];
	unsigned char* pPendingOut;     // 0x20
	unsigned int nPending;          // 0x28
};

struct Stream_140BDA050
{
	unsigned char* pNextIn;         // 0x00
	unsigned int nAvailIn;          // 0x08
	unsigned int nTotalIn;          // 0x0C
	unsigned char* pNextOut;        // 0x10
	unsigned int nAvailOut;         // 0x18
	unsigned int nTotalOut;         // 0x1C
	char* pMsg;                     // 0x20
	DeflateState_140BDA050* pState; // 0x28
};

void sub_0000000140BDEAB0(DeflateState_140BDA050* pState);   // 0x0000000140BDEAB0

// 0x0000000140BDA050
void sub_0000000140BDA050(Stream_140BDA050* pStream)
{
	unsigned int nLength;
	DeflateState_140BDA050* pState = pStream->pState;

	sub_0000000140BDEAB0(pState);
	nLength = pState->nPending;
	if (nLength > pStream->nAvailOut)
		nLength = pStream->nAvailOut;
	if (nLength == 0)
		return;

	memcpy(pStream->pNextOut, pState->pPendingOut, nLength);
	pStream->pNextOut += nLength;
	pState->pPendingOut += nLength;
	pStream->nTotalOut += nLength;
	pStream->nAvailOut -= nLength;
	pState->nPending -= nLength;
	if (pState->nPending == 0)
		pState->pPendingOut = pState->pPendingBuf;
}
