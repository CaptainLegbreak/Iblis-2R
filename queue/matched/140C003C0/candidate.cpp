struct Payload_1410B91F0
{
	void* aData[5];

	Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};

struct Tag_140C003C0
{
};

void sub_0000000140BFF5F0(void* pUnused, int nFirst, void* pThird, void* pFourth, void* pFifth, int nSixth, Payload_1410B91F0 tPayload);   // 0x0000000140BFF5F0

// Forwards to sub_0000000140BFF5F0, reading the two counts through their pointers and passing the payload by value.
// 0x0000000140C003C0
void sub_0000000140C003C0(void* pUnused, const int* pFirst, void* pThird, void* pFourth, void* pFifth, const int* pSixth, Payload_1410B91F0 tPayload)
{
	sub_0000000140BFF5F0(nullptr, *pFirst, pThird, pFourth, pFifth, *pSixth, tPayload);
}
