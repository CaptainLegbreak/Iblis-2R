void sub_0000000140069E00(void* pString, const char* szText, unsigned long long nLength);   // 0x0000000140069E00
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Record_140C34240
{
	char aUnknown00[0x68];
	int n68;                                // 0x68
	char aUnknown6C[4];
	char aString70[0x30];                   // 0x70
	short nA0;                              // 0xA0
	char aUnknownA2[6];
	char* pBuffer;                          // 0xA8
	unsigned long long nLength;             // 0xB0
	char aUnknownB8[0x18];
	int nD0;                                // 0xD0
	char aUnknownD4[4];
	char aStringD8[0x28];                   // 0xD8
	short n100;                             // 0x100
	char aUnknown102[2];
	int n104;                               // 0x104
};

// Resets the record: both strings set to the empty text, the inline buffer emptied, the counters cleared.
// 0x0000000140C34240
void sub_0000000140C34240(Record_140C34240* pThis)
{
	pThis->n68 = 0;
	sub_0000000140069E00(pThis->aString70, g_00000001415F6C40, 0);
	pThis->nA0 = 0;
	pThis->pBuffer[0] = 0;
	pThis->nLength = 0;
	pThis->nD0 = 0;
	sub_0000000140069E00(pThis->aStringD8, g_00000001415F6C40, 0);
	pThis->n100 = 0;
	pThis->n104 = 0;
}
