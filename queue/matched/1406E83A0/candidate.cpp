void sub_00000001406E8310(void* p1, void* p2);   // 0x00000001406E8310
void protobuf_AddDesc_common_stat_entry_2eproto();   // 0x00000001406E8430
void* sub_00000001409F0070();   // 0x00000001409F0070
struct Owned_1406A91E0;
void* sub_00000001409F03A0(void* pManager, void* pKey, Owned_1406A91E0* pValue);   // 0x00000001409F03A0
extern void* StatEntry_default_instance_;   // 0x0000000141CEDCA0
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* StatEntry_descriptor_;   // 0x0000000141E093A0

// 0x00000001406E83A0
void sub_00000001406E83A0(void* p1, void* p2)
{
    sub_00000001406E8310(p1, p2);
    void* pValue = StatEntry_default_instance_;
    if (!pValue)
    {
        protobuf_AddDesc_common_stat_entry_2eproto();
        pValue = StatEntry_default_instance_;
    }
    void* pKey = (void*)StatEntry_descriptor_;
    void* pManager = sub_00000001409F0070();
    sub_00000001409F03A0(pManager, pKey, (Owned_1406A91E0*)pValue);
}
