class Holder
{
public:
    virtual ~Holder();
};
extern Holder* g_0000000141D21048;   // 0x0000000141D21048
// iblis: differs this unit deletes the object through its virtual destructor, so it needs the class type
namespace google { namespace protobuf { namespace internal { class GeneratedMessageReflection; } } }
extern const ::google::protobuf::internal::GeneratedMessageReflection* ChannelId_reflection_;   // 0x0000000141E785E8

// 0x00000001411EBEE0
void sub_00000001411EBEE0()
{
    delete g_0000000141D21048;
    delete ((Holder*)ChannelId_reflection_);
}
