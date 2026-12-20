// Ported by tools/clone_port.py from the verified 0x0000000141211B10 (Object_14125FC70::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_000000014125FC70 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_1412617C0;
bool sub_00000001412617C0(::google::protobuf::io::CodedInputStream* input, Message_1412617C0* value);   // 0x00000001412617C0

class SubMessage_14125E7C0;
class Message_14125E7C0;
SubMessage_14125E7C0* sub_000000014125E7C0(Message_14125E7C0* pThis);   // 0x000000014125E7C0

// the message whose vtable at slot 0 has 0x0000000141211A10 (its deleting destructor)
class Object_14125FC70 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_14125FC70();

    bool sub_000000014125FC70(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1412617C0* field1_;
};

// 0x000000014125FC70
bool Object_14125FC70::sub_000000014125FC70(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_1412617C0 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001412617C0(input, reinterpret_cast<Message_1412617C0*>(sub_000000014125E7C0(reinterpret_cast<Message_14125E7C0*>(this)))));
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
