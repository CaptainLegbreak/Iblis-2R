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

extern char g_0000000141C1BEE0[]; // 0x141C1BEE0
void sub_000000014075F1C0(); // 0x14075F1C0

// 0x1402969A0
void TEXT_AddQuestDialog(D2TextHeaderStrc* header, unsigned short stringId, int menu)
{
    D2_ASSERT(header);
    sub_000000014075F1C0();
    auto* allocator = reinterpret_cast<TextAllocator*>(g_0000000141C1BEE0);
    auto* node = static_cast<DialogNode*>(allocator->Allocate(sizeof(DialogNode), 16));
    node->state = 0;
    node->next = header->head;
    node->stringId = stringId;
    node->menu = menu;
    ++header->count;
    header->head = node;
}
