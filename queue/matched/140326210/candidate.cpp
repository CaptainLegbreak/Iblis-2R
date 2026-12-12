// True for the characters a name may hold: letters, digits, space and '-'.
// 0x0000000140326210
bool sub_0000000140326210(int nChar)
{
	if (nChar >= 'a' && nChar <= 'z')
	{
		return true;
	}
	if (nChar >= 'A' && nChar <= 'Z')
	{
		return true;
	}
	if (nChar >= '0' && nChar <= '9')
	{
		return true;
	}
	if (nChar == ' ' || nChar == '-')
	{
		return true;
	}
	return false;
}
