struct Object_140D7D990
{
	virtual ~Object_140D7D990();
};

extern void* g_0000000141DEB900;   // 0x0000000141DEB900
extern void* g_0000000141F64DF0;   // 0x0000000141F64DF0

// 0x0000000140D7D990
void sub_0000000140D7D990()
{
	delete static_cast<Object_140D7D990*>(g_0000000141DEB900);
	delete static_cast<Object_140D7D990*>(g_0000000141F64DF0);
}
