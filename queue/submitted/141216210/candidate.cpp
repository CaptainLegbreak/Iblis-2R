// Ported by tools/clone_port.py from the verified 0x0000000141211B10 (Object_141216210::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_0000000141216210 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class CodedInput_14122C5C0;
class Message_141184D70;
bool sub_00000001411904D0(CodedInput_14122C5C0* input, Message_141184D70* value);   // 0x00000001411904D0

class SubMessage_141170AA0;
class Message_141170AA0;
SubMessage_141170AA0* sub_0000000141170AA0(Message_141170AA0* pThis);   // 0x0000000141170AA0

// the message whose vtable at slot 0 has 0x0000000141211A10 (its deleting destructor)
class Object_141216210 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_141216210();

    bool sub_0000000141216210(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
};

// 0x0000000141216210
bool Object_141216210::sub_0000000141216210(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_1411904D0 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001411904D0(reinterpret_cast<CodedInput_14122C5C0*>(input), reinterpret_cast<Message_141184D70*>(sub_0000000141170AA0(reinterpret_cast<Message_141170AA0*>(this)))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectAtEnd()) goto success;
        break;
      }

      default: {
      handle_unusual:
        if (tag == 0 ||
            ::google::protobuf::internal::WireFormatLite::GetTagWireType(tag) ==
            ::google::protobuf::internal::WireFormatLite::WIRETYPE_END_GROUP) {
          goto success;
        }
        DO_(::google::protobuf::internal::WireFormat::SkipField(
              input, tag, mutable_unknown_fields()));
        break;
      }
    }
  }
success:
  return true;
failure:
  return false;
#undef DO_
}
