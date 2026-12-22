struct Object_140D73900
{
    virtual ~Object_140D73900();
};

extern Object_140D73900* LobbyActivityChanged_default_instance_;   // 0x0000000141DEB8D0
extern void* LobbyActivityChanged_reflection_;   // 0x0000000141F64D68

// 0x0000000140D73900
void sub_0000000140D73900()
{
    delete LobbyActivityChanged_default_instance_;
    delete (Object_140D73900*)LobbyActivityChanged_reflection_;
}
