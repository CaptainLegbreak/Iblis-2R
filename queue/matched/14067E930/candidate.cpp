struct Choice;
struct FocusState {
    unsigned char pad[376];
    Choice* current;
};
struct UI {
    unsigned char pad[208];
    FocusState* group;
};
struct List {
    unsigned char pad[328];
    int selected;
};
struct OptionalSelection {
    unsigned char pad[280];
    int value;
    bool valid;
};
struct Choice {
    unsigned char pad[1372];
    int index;
    unsigned char gap[56];
    List* list;
    OptionalSelection* selection;
};
extern UI* g_0000000141EF6910; // 0x141EF6910

// 0x14067E930
bool sub_000000014067E930(Choice* choice)
{
    bool selected = false;
    if (choice->list)
        selected = choice->list->selected == choice->index;
    else if (choice->selection)
        selected = (choice->selection->valid ? choice->selection->value : -1) == choice->index;
    return selected || g_0000000141EF6910->group->current == choice;
}
