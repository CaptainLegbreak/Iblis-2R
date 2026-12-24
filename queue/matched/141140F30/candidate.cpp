// Returns the global instance, creating it on first use.
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();   // 0x0000000141140B80
struct Deletable_0000000141140B10;
extern Deletable_0000000141140B10* g_0000000141D20958;   // 0x0000000141D20958

// 0x0000000141140F30
void* sub_0000000141140F30()
{
    if (!((void*)g_0000000141D20958))
        protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fentity_types_2eproto();
    return ((void*)g_0000000141D20958);
}
