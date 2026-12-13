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

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141D1D088[];   // 0x0000000141D1D088
extern char g_0000000141D1D118[];   // 0x0000000141D1D118
Widget* sub_000000014068FC60(UI*, const char*);   // 0x000000014068FC60

static inline Widget* FindWidget_140C04930(const char* szName)
{
	if (!g_0000000141EF6910)
		return nullptr;
	return sub_000000014068FC60(g_0000000141EF6910, szName);
}

static inline bool IsLobby_140C04930()
{
	return g_0000000141EF6910 && g_0000000141EF6910->bD9;
}

static inline bool IsShown_140C04930()
{
	return !g_0000000141EF6910 || g_0000000141EF6910->bD8;
}

// 0x0000000140C04930
void* sub_0000000140C04930()
{
	if (IsLobby_140C04930())
		return g_0000000141D1D088;
	Widget* pPanel = FindWidget_140C04930("LobbyChatPanel");
	if (IsShown_140C04930() && pPanel && pPanel->visible)
		return g_0000000141D1D118;
	return nullptr;
}
