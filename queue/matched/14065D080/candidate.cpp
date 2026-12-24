struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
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

// 0x14065D080
void sub_000000014065D080(Widget* panel)
{
    auto root = reinterpret_cast<D2Object140CB0CD0Strc*>(panel);
    panel->children[0] = ((void*)sub_00000001405F7C10((Object_00000001405F7C10*)root, panel->entries[0].name));
    panel->children[1] = ((void*)sub_00000001405F7C10((Object_00000001405F7C10*)root, panel->entries[1].name));
    panel->children[2] = ((void*)sub_00000001405F7C10((Object_00000001405F7C10*)root, panel->entries[2].name));
    panel->children[3] = ((void*)sub_00000001405F7C10((Object_00000001405F7C10*)root, panel->entries[3].name));
}
