// 0x00000001406EB560  registers two generated messages' default instances by name, building them on first use.

struct Deletable_00000001406EB5E0
{
    virtual ~Deletable_00000001406EB5E0();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406EB5E0* Item_default_instance_;   // 0x0000000141CEDCC0
extern Deletable_00000001406EB5E0* g_0000000141CEDCB8;   // 0x0000000141CEDCB8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* Item_descriptor_;   // 0x0000000141E093F8
extern const ::google::protobuf::Descriptor* InventoryState_descriptor_;   // 0x0000000141E093E8

void sub_00000001406EB4D0(void* p1, void* p2);   // 0x00000001406EB4D0
void protobuf_AddDesc_common_inventory_state_2eproto();   // 0x00000001406EB650
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001406EB560
void* sub_00000001406EB560(void* p1, void* p2)
{
    sub_00000001406EB4D0(p1, p2);
    Deletable_00000001406EB5E0* pFirst = Item_default_instance_;
    if (!pFirst)
    {
        protobuf_AddDesc_common_inventory_state_2eproto();
        pFirst = Item_default_instance_;
    }
    void* pFirstName = (void*)Item_descriptor_;
    void* pRegistry = sub_00000001409F0070();
    sub_00000001409F03A0(pRegistry, pFirstName, reinterpret_cast<Owned_1406A91E0*>(pFirst));
    Deletable_00000001406EB5E0* pSecond = g_0000000141CEDCB8;
    if (!pSecond)
    {
        protobuf_AddDesc_common_inventory_state_2eproto();
        pSecond = g_0000000141CEDCB8;
    }
    void* pSecondName = (void*)InventoryState_descriptor_;
    pRegistry = sub_00000001409F0070();
    return sub_00000001409F03A0(pRegistry, pSecondName, reinterpret_cast<Owned_1406A91E0*>(pSecond));
}
