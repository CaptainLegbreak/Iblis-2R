struct Payload_14113D830
{
	void* aData[2];

	Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};

struct Tag_140C7BCE0
{
};

void sub_0000000140C7AE90(Tag_140C7BCE0 tTag, int nFirst, void* pThird, void* pFourth, void* pFifth, int nSixth, Payload_14113D830 tPayload);   // 0x0000000140C7AE90

// Forwards to sub_0000000140C7AE90, reading the two counts through their pointers and passing the payload by value.
// 0x0000000140C7BCE0
void sub_0000000140C7BCE0(void* pUnused, const int* pFirst, void* pThird, void* pFourth, void* pFifth, const int* pSixth, Payload_14113D830 tPayload)
{
	sub_0000000140C7AE90(Tag_140C7BCE0(), *pFirst, pThird, pFourth, pFifth, *pSixth, tPayload);
}
