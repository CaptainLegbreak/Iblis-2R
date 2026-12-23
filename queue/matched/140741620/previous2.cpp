struct Object_140741620
{
	virtual ~Object_140741620();
};

extern void* CharacterDeleted_default_instance_;   // 0x0000000141DDCE20
extern void* CharacterDeleted_reflection_;   // 0x0000000141EF8470

// 0x0000000140741620
void sub_0000000140741620()
{
	delete static_cast<Object_140741620*>(CharacterDeleted_default_instance_);
	delete static_cast<Object_140741620*>(CharacterDeleted_reflection_);
}
