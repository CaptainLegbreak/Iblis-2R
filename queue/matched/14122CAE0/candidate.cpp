// Ported by tools/clone_port.py from the verified 0x0000000141211B10 (Object_14122CAE0::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_000000014122CAE0 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_14122E630;
bool sub_000000014122E630(::google::protobuf::io::CodedInputStream* input, Message_14122E630* value);   // 0x000000014122E630

class SubMessage_14122B450;
class Message_14122B450;
SubMessage_14122B450* sub_000000014122B450(Message_14122B450* pThis);   // 0x000000014122B450

// the message whose vtable at slot 0 has 0x0000000141211A10 (its deleting destructor)
class Object_14122CAE0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_14122CAE0();

    bool sub_000000014122CAE0(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14122E630* field1_;
};

// 0x000000014122CAE0
bool Object_14122CAE0::sub_000000014122CAE0(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_14122E630 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014122E630(input, reinterpret_cast<Message_14122E630*>(sub_000000014122B450(reinterpret_cast<Message_14122B450*>(this)))));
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
