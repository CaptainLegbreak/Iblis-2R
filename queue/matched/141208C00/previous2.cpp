struct Object_141208C00
{
	virtual ~Object_141208C00();
};

extern void* g_0000000141E0FE58;   // 0x0000000141E0FE58
extern void* SemanticVersion_reflection_;   // 0x0000000141F66F80

// 0x0000000141208C00
void sub_0000000141208C00()
{
	delete static_cast<Object_141208C00*>(g_0000000141E0FE58);
	delete static_cast<Object_141208C00*>(SemanticVersion_reflection_);
}
