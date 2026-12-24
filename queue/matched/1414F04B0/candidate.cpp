// 0x00000001414F04B0
int sub_00000001414F04B0(int nType)
{
	switch (nType)
	{
	case 1:
		return 1;
	case 2:
		return 2;
	case 0:
	case 3:
	case 10:
		return 4;
	case 4:
	case 5:
	case 6:
	case 7:
	case 9:
	case 11:
		return 8;
	default:
		return 0;
	}
}
