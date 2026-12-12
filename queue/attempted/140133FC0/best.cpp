struct Key_0000000140133FC0
{
	unsigned long long nValue;
};

// 0x0000000140136890
__declspec(noinline) void sub_0000000140136890(Key_0000000140133FC0* pKey)
{
	pKey->nValue += 0x7D840B173AA3600Dull;
}

// 0x0000000140133FC0
Key_0000000140133FC0* sub_0000000140133FC0(Key_0000000140133FC0* pResult)
{
	Key_0000000140133FC0 tKey;
	tKey.nValue = 0x092A7BFA0381BD34ull;
	sub_0000000140136890(&tKey);
	*pResult = tKey;
	return pResult;
}
