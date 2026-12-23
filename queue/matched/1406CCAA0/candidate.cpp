struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
struct NameEntry {
    const char* name;
    unsigned char reserved[32];
};
struct Widget {
    unsigned char reserved[1368];
    void* children[4];
    unsigned char padding[40];
    NameEntry entries[4];
};

// 0x1406CCAA0
void sub_00000001406CCAA0(Widget* panel)
{
    auto root = reinterpret_cast<D2Object140D33A80Strc*>(panel);
    panel->children[0] = ((void*)sub_0000000140667550((Object_0000000140667550*)root, panel->entries[0].name));
    panel->children[1] = ((void*)sub_0000000140667550((Object_0000000140667550*)root, panel->entries[1].name));
    panel->children[2] = ((void*)sub_0000000140667550((Object_0000000140667550*)root, panel->entries[2].name));
    panel->children[3] = ((void*)sub_0000000140667550((Object_0000000140667550*)root, panel->entries[3].name));
}
