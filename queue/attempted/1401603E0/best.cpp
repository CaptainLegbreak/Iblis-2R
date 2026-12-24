struct Id_1401603E0
{
	unsigned long long nValue;
	unsigned long long nExtra;

	Id_1401603E0() : nValue(0) {}
};

struct Object_1401603E0
{
	char pad00[0x52];
	bool bDetached;        // +0x52
	char pad53[0x1D];
	Id_1401603E0 tId;      // +0x70

	unsigned int GetHighId();
};

// 0x00000001401603E0
unsigned int Object_1401603E0::GetHighId()
{
	Id_1401603E0 tCopy;
	if (!bDetached)
	{
		tCopy = tId;
	}
	unsigned long long nValue = *(volatile unsigned long long*)&tCopy.nValue;
	return (unsigned int)(nValue >> 32);
}
