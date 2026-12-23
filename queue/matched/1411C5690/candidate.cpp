// Returns the global instance, creating it on first use.
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x00000001411C52E0
struct Deletable_00000001411C5270;
extern Deletable_00000001411C5270* g_0000000141E0FB80;   // 0x0000000141E0FB80

// 0x00000001411C5690
void* sub_00000001411C5690()
{
    if (!((void*)g_0000000141E0FB80))
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    return ((void*)g_0000000141E0FB80);
}
