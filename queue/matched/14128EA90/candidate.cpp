// Registers nine generated messages' default instances by name, building them on first use.
struct Object { virtual ~Object(); };
struct Owned_140718EE0 { virtual ~Owned_140718EE0(); };
extern Object* g_141E103D8;   // 0x0000000141E103D8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Object* g_0000000141E103B8;   // 0x0000000141E103B8
extern Object* g_0000000141E103A0;   // 0x0000000141E103A0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Object* g_141E103A8;   // 0x0000000141E103A8
// iblis: differs the same default instance; the other unit names it by its own message type
extern Object* UnsignedFieldRestriction_default_instance_;   // 0x0000000141E103D0
extern Object* g_141E103E0;   // 0x0000000141E103E0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Object* g_0000000141E103B0;   // 0x0000000141E103B0
// iblis: differs the same default instance; the other unit names it by its own message type
extern Object* g_0000000141E103C0;   // 0x0000000141E103C0
extern Object* g_0000000141E103C8;   // 0x0000000141E103C8
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* BGSFieldOptions_descriptor_;   // 0x0000000141F67B10
extern const ::google::protobuf::Descriptor* FieldRestriction_descriptor_;   // 0x0000000141F67B38
extern const ::google::protobuf::Descriptor* RepeatedFieldRestriction_descriptor_;   // 0x0000000141F67B88
extern const ::google::protobuf::Descriptor* SignedFieldRestriction_descriptor_;   // 0x0000000141F67AF0
extern const ::google::protobuf::Descriptor* UnsignedFieldRestriction_descriptor_;   // 0x0000000141F67B30
extern const ::google::protobuf::Descriptor* FloatFieldRestriction_descriptor_;   // 0x0000000141F67B80
extern const ::google::protobuf::Descriptor* StringFieldRestriction_descriptor_;   // 0x0000000141F67B68
extern const ::google::protobuf::Descriptor* EntityIdRestriction_descriptor_;   // 0x0000000141F67B28
extern const ::google::protobuf::Descriptor* MessageFieldRestriction_descriptor_;   // 0x0000000141F67B60
void sub_14128EA00(void* pArg1, void* pArg2);   // 0x000000014128EA00
void protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto();   // 0x000000014128EEF0
void* sub_140A69D80();   // 0x0000000140A69D80
void* sub_140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x000000014128EA90
void* sub_000000014128EA90(void* pArg1, void* pArg2)
{
    sub_14128EA00(pArg1, pArg2);
    Object* d; void* n; void* r;
    d = g_141E103D8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto(); d = g_141E103D8; } n = (void*)BGSFieldOptions_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E103B8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto(); d = g_0000000141E103B8; } n = (void*)FieldRestriction_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E103A0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto(); d = g_0000000141E103A0; } n = (void*)RepeatedFieldRestriction_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E103A8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto(); d = g_141E103A8; } n = (void*)SignedFieldRestriction_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = UnsignedFieldRestriction_default_instance_; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto(); d = UnsignedFieldRestriction_default_instance_; } n = (void*)UnsignedFieldRestriction_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_141E103E0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto(); d = g_141E103E0; } n = (void*)FloatFieldRestriction_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E103B0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto(); d = g_0000000141E103B0; } n = (void*)StringFieldRestriction_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E103C0; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto(); d = g_0000000141E103C0; } n = (void*)EntityIdRestriction_descriptor_; r = sub_140A69D80(); sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
    d = g_0000000141E103C8; if (!d) { protobuf_AddDesc_bgs_2flow_2fpb_2fclient_2fglobal_extensions_2ffield_options_2eproto(); d = g_0000000141E103C8; } n = (void*)MessageFieldRestriction_descriptor_; r = sub_140A69D80(); return sub_140A6A0B0(r, n, reinterpret_cast<Owned_140718EE0*>(d));
}
