struct Widget_140ED77A0
{
	char pad00[0x14];
	unsigned short nFlags;   // +0x14

	void sub_0000000140ED77D0();   // 0x0000000140ED77D0
	void sub_0000000140ED7A80();   // 0x0000000140ED7A80
	void sub_0000000140ED7510();   // 0x0000000140ED7510
	bool Refresh();
};

// 0x0000000140ED77A0
bool Widget_140ED77A0::Refresh()
{
	nFlags &= ~8;
	sub_0000000140ED77D0();
	sub_0000000140ED7A80();
	sub_0000000140ED7510();
	return true;
}
