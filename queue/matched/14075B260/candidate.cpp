// 0x000000014075B260  registers two generated messages' default instances by name, building them on first use.

struct Deletable_000000014075B2E0
{
    virtual ~Deletable_000000014075B2E0();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern Deletable_000000014075B2E0* Item_default_instance_;   // 0x0000000141DDCEC8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Deletable_000000014075B2E0* g_0000000141DDCED0;   // 0x0000000141DDCED0
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* Item_descriptor_;   // 0x0000000141EF8660
extern void* InventoryState_descriptor_;   // 0x0000000141EF8650

void sub_000000014075B1D0(void* p1, void* p2);   // 0x000000014075B1D0
void protobuf_AddDesc_common_inventory_state_2eproto();   // 0x000000014075B350
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014075B260
void* sub_000000014075B260(void* p1, void* p2)
{
    sub_000000014075B1D0(p1, p2);
    Deletable_000000014075B2E0* pFirst = Item_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_common_inventory_state_2eproto();
        pFirst = Item_default_instance_;
    }
    void* pFirstName = Item_descriptor_;
    void* pRegistry = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pRegistry, pFirstName, reinterpret_cast<Owned_140718EE0*>(pFirst));
    Deletable_000000014075B2E0* pSecond = g_0000000141DDCED0;
    if (!pSecond)
    {
        protobuf_AddDesc_common_inventory_state_2eproto();
        pSecond = g_0000000141DDCED0;
    }
    void* pSecondName = InventoryState_descriptor_;
    pRegistry = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pRegistry, pSecondName, reinterpret_cast<Owned_140718EE0*>(pSecond));
}
