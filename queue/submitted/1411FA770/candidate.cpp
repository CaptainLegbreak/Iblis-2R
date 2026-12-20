// Ported by tools/clone_port.py from the verified 0x0000000141211B10 (Object_1411FA770::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_00000001411FA770 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_1411FE060;
bool sub_00000001411FE060(::google::protobuf::io::CodedInputStream* input, Message_1411FE060* value);   // 0x00000001411FE060

class SubMessage_1411F8B10;
class Message_1411F8B10;
SubMessage_1411F8B10* sub_00000001411F8B10(Message_1411F8B10* pThis);   // 0x00000001411F8B10

// the message whose vtable at slot 0 has 0x0000000141211A10 (its deleting destructor)
class Object_1411FA770 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_1411FA770();

    bool sub_00000001411FA770(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
};

// 0x00000001411FA770
bool Object_1411FA770::sub_00000001411FA770(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_1411FE060 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001411FE060(input, reinterpret_cast<Message_1411FE060*>(sub_00000001411F8B10(reinterpret_cast<Message_1411F8B10*>(this)))));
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
