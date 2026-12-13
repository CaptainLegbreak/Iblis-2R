#include "D2Assert.h"

struct DialogNode {
    unsigned short stringId;
    unsigned short state;
    int menu;
    DialogNode* next;
};

struct D2TextHeaderStrc {
    short count;
    DialogNode* head;
};

struct TextAllocator {
    virtual void Reserved();
    virtual void* Allocate(unsigned long long size, unsigned long long alignment);
};

extern char g_0000000141D0B100[]; // 0x141D0B100
void sub_00000001407D0100(); // 0x1407D0100

// 0x1402E0910
void TEXT_AddQuestDialog(D2TextHeaderStrc* header, unsigned short stringId, int menu)
{
    D2_ASSERT(header);
    sub_00000001407D0100();
    auto* allocator = reinterpret_cast<TextAllocator*>(g_0000000141D0B100);
    auto* node = static_cast<DialogNode*>(allocator->Allocate(sizeof(DialogNode), 16));
    node->state = 0;
    node->next = header->head;
    node->stringId = stringId;
    node->menu = menu;
    ++header->count;
    header->head = node;
}
