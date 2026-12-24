struct UI
{
	char unk0x00[0xD8];
	bool bD8;   // 0xD8
	bool bD9;   // 0xD9
};

struct Widget
{
	char unk0x00[0x51];
	bool visible;   // 0x51
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern char g_0000000141C2DEB0[];   // 0x0000000141C2DEB0
extern char g_0000000141C2DF40[];   // 0x0000000141C2DF40
Widget* sub_0000000140620140(UI*, const char*);   // 0x0000000140620140

static inline Widget* FindWidget_140B89EB0(const char* szName)
{
	if (!g_0000000141E076A8)
		return nullptr;
	return sub_0000000140620140(g_0000000141E076A8, szName);
}

static inline bool IsLobby_140B89EB0()
{
	return g_0000000141E076A8 && g_0000000141E076A8->bD9;
}

static inline bool IsShown_140B89EB0()
{
	return !g_0000000141E076A8 || g_0000000141E076A8->bD8;
}

// 0x0000000140B89EB0
void* sub_0000000140B89EB0()
{
	if (IsLobby_140B89EB0())
		return g_0000000141C2DEB0;
	Widget* pPanel = FindWidget_140B89EB0("LobbyChatPanel");
	if (IsShown_140B89EB0() && pPanel && pPanel->visible)
		return g_0000000141C2DF40;
	return nullptr;
}
