// Registers five generated messages' default instances by name, building them on first use.

struct Deletable_0000000140714120
{
    virtual ~Deletable_0000000140714120();
};
struct Owned_140718EE0
{
    virtual ~Owned_140718EE0();
};

extern void* FileOptions_default_instance_;   // 0x0000000141DEA160
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141DEA288;   // 0x0000000141DEA288
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* LogMessageOptions_default_instance_;   // 0x0000000141DEA148
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* g_0000000141DEA140;   // 0x0000000141DEA140
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* LogFieldOptions_default_instance_;   // 0x0000000141DEA168
// iblis: differs the same default instance; the other unit names it by its own message type
extern void* FileOptions_descriptor_;   // 0x0000000141EFC118
extern void* MessageOptions_descriptor_;   // 0x0000000141EFBFF8
extern void* LogMessageOptions_descriptor_;   // 0x0000000141EFC108
extern void* FieldOptions_descriptor_;   // 0x0000000141EFC100
extern void* LogFieldOptions_descriptor_;   // 0x0000000141EFC140

void sub_0000000140818A00(void* p1, void* p2);   // 0x0000000140818A00
void protobuf_AddDesc_telemetry_extensions_2eproto();   // 0x0000000140818DA0
void* sub_0000000140A69D80();   // 0x0000000140A69D80
void* sub_0000000140A6A0B0(void* pRegistry, void* pName, Owned_140718EE0* pDescriptor);   // 0x0000000140A6A0B0

// 0x0000000140818A90
void* sub_0000000140818A90(void* pArg1, void* pArg2)
{
    sub_0000000140818A00(pArg1, pArg2);
    Deletable_0000000140714120* p1 = (Deletable_0000000140714120*)FileOptions_default_instance_;
    if (!p1) { protobuf_AddDesc_telemetry_extensions_2eproto(); p1 = (Deletable_0000000140714120*)FileOptions_default_instance_; }
    void* pN1 = FileOptions_descriptor_;
    void* pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN1, reinterpret_cast<Owned_140718EE0*>(p1));
    Deletable_0000000140714120* p2 = (Deletable_0000000140714120*)g_0000000141DEA288;
    if (!p2) { protobuf_AddDesc_telemetry_extensions_2eproto(); p2 = (Deletable_0000000140714120*)g_0000000141DEA288; }
    void* pN2 = MessageOptions_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN2, reinterpret_cast<Owned_140718EE0*>(p2));
    Deletable_0000000140714120* p3 = (Deletable_0000000140714120*)LogMessageOptions_default_instance_;
    if (!p3) { protobuf_AddDesc_telemetry_extensions_2eproto(); p3 = (Deletable_0000000140714120*)LogMessageOptions_default_instance_; }
    void* pN3 = LogMessageOptions_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN3, reinterpret_cast<Owned_140718EE0*>(p3));
    Deletable_0000000140714120* p4 = (Deletable_0000000140714120*)g_0000000141DEA140;
    if (!p4) { protobuf_AddDesc_telemetry_extensions_2eproto(); p4 = (Deletable_0000000140714120*)g_0000000141DEA140; }
    void* pN4 = FieldOptions_descriptor_;
    pReg = sub_0000000140A69D80();
    sub_0000000140A6A0B0(pReg, pN4, reinterpret_cast<Owned_140718EE0*>(p4));
    Deletable_0000000140714120* p5 = (Deletable_0000000140714120*)LogFieldOptions_default_instance_;
    if (!p5) { protobuf_AddDesc_telemetry_extensions_2eproto(); p5 = (Deletable_0000000140714120*)LogFieldOptions_default_instance_; }
    void* pN5 = LogFieldOptions_descriptor_;
    pReg = sub_0000000140A69D80();
    return sub_0000000140A6A0B0(pReg, pN5, reinterpret_cast<Owned_140718EE0*>(p5));
}
