struct Object_14124F840
{
	virtual ~Object_14124F840();
};

extern void* g_0000000141E10120;   // 0x0000000141E10120
extern void* g_0000000141F67578;   // 0x0000000141F67578

// 0x000000014124F840
void sub_000000014124F840()
{
	delete static_cast<Object_14124F840*>(g_0000000141E10120);
	delete static_cast<Object_14124F840*>(g_0000000141F67578);
}
