// Registers five generated messages' default instances by name, building them on first use.

struct Deletable_00000001406A4420
{
    virtual ~Deletable_00000001406A4420();
};
struct Owned_1406A91E0
{
    virtual ~Owned_1406A91E0();
};

extern Deletable_00000001406A4420* FileOptions_default_instance_;   // 0x0000000141CFAF50
extern Deletable_00000001406A4420* g_0000000141CFAF40;   // 0x0000000141CFAF40
extern Deletable_00000001406A4420* LogMessageOptions_default_instance_;   // 0x0000000141CFAF58
extern Deletable_00000001406A4420* g_0000000141CFAF60;   // 0x0000000141CFAF60
extern Deletable_00000001406A4420* LogFieldOptions_default_instance_;   // 0x0000000141CFAF38
namespace google { namespace protobuf { class Descriptor; } }
extern const ::google::protobuf::Descriptor* FileOptions_descriptor_;   // 0x0000000141E0CEA8
extern const ::google::protobuf::Descriptor* MessageOptions_descriptor_;   // 0x0000000141E0CD88
extern const ::google::protobuf::Descriptor* LogMessageOptions_descriptor_;   // 0x0000000141E0CE98
extern const ::google::protobuf::Descriptor* FieldOptions_descriptor_;   // 0x0000000141E0CE90
extern const ::google::protobuf::Descriptor* LogFieldOptions_descriptor_;   // 0x0000000141E0CED0

void sub_00000001407A78E0(void* p1, void* p2);   // 0x00000001407A78E0
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x00000001407A7C80
void* sub_00000001409F0070();   // 0x00000001409F0070
void* sub_00000001409F03A0(void* pRegistry, void* pName, Owned_1406A91E0* pDescriptor);   // 0x00000001409F03A0

// 0x00000001407A7970
void* sub_00000001407A7970(void* pArg1, void* pArg2)
{
    sub_00000001407A78E0(pArg1, pArg2);
    Deletable_00000001406A4420* p1 = FileOptions_default_instance_;
    if (!p1) { protobuf_AddDesc_telemetry_extensions_2eproto(); p1 = FileOptions_default_instance_; }
    void* pN1 = (void*)FileOptions_descriptor_;
    void* pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN1, reinterpret_cast<Owned_1406A91E0*>(p1));
    Deletable_00000001406A4420* p2 = g_0000000141CFAF40;
    if (!p2) { protobuf_AddDesc_telemetry_extensions_2eproto(); p2 = g_0000000141CFAF40; }
    void* pN2 = (void*)MessageOptions_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN2, reinterpret_cast<Owned_1406A91E0*>(p2));
    Deletable_00000001406A4420* p3 = LogMessageOptions_default_instance_;
    if (!p3) { protobuf_AddDesc_telemetry_extensions_2eproto(); p3 = LogMessageOptions_default_instance_; }
    void* pN3 = (void*)LogMessageOptions_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN3, reinterpret_cast<Owned_1406A91E0*>(p3));
    Deletable_00000001406A4420* p4 = g_0000000141CFAF60;
    if (!p4) { protobuf_AddDesc_telemetry_extensions_2eproto(); p4 = g_0000000141CFAF60; }
    void* pN4 = (void*)FieldOptions_descriptor_;
    pReg = sub_00000001409F0070();
    sub_00000001409F03A0(pReg, pN4, reinterpret_cast<Owned_1406A91E0*>(p4));
    Deletable_00000001406A4420* p5 = LogFieldOptions_default_instance_;
    if (!p5) { protobuf_AddDesc_telemetry_extensions_2eproto(); p5 = LogFieldOptions_default_instance_; }
    void* pN5 = (void*)LogFieldOptions_descriptor_;
    pReg = sub_00000001409F0070();
    return sub_00000001409F03A0(pReg, pN5, reinterpret_cast<Owned_1406A91E0*>(p5));
}
