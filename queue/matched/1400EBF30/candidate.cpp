struct Registry_140244490
{
	char aPad[0x488];
	char tField;                    // +0x488
};

Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
struct Flags_00000001400EBF30
{
	bool bFirst;
	bool bSecond;
};

void sub_000000014006E4A0(char* pTarget, const void* pEvent);   // 0x000000014006E4A0
extern int g_00000001418E7528;   // 0x00000001418E7528

// 0x00000001400EBF30
void sub_00000001400EBF30()
{
	Registry_140244490* pValue = sub_0000000140244490();
	Flags_00000001400EBF30 tFlags;
	tFlags.bFirst = false;
	tFlags.bSecond = false;
	sub_000000014006E4A0((char*)&pValue->tField, (const void*)&tFlags);
	g_00000001418E7528 = 0;
}
