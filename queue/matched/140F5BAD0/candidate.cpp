struct Widget_140F5BAD0
{
	char pad00[0x14];
	unsigned short nFlags;   // +0x14

	void sub_0000000140F5BB00();   // 0x0000000140F5BB00
	void sub_0000000140F5BDB0();   // 0x0000000140F5BDB0
	void sub_0000000140F5B840();   // 0x0000000140F5B840
	bool Refresh();
};

// 0x0000000140F5BAD0
bool Widget_140F5BAD0::Refresh()
{
	nFlags &= ~8;
	sub_0000000140F5BB00();
	sub_0000000140F5BDB0();
	sub_0000000140F5B840();
	return true;
}
