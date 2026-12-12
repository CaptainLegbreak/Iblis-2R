// 0x000000014153FB90
bool sub_000000014153FB90(unsigned short nVendorId, unsigned short nProductId, int nVersion)
{
	bool bResult = false;
	if (0x54C == nVendorId && (0x5C4 == nProductId || 0x9CC == nProductId))
	{
		if (nVersion >= 0x17)
		{
			bResult = true;
		}
	}
	return bResult;
}
