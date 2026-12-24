// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_141103CB0;
bool sub_000000014110CF50(::google::protobuf::io::CodedInputStream* input, Message_141103CB0* value);   // 0x000000014110CF50
class Message_1410F5360;
bool sub_000000014110A900(::google::protobuf::io::CodedInputStream* input, Message_1410F5360* value);   // 0x000000014110A900

// the message whose vtable at slot 0 has 0x0000000141104800 (its deleting destructor)
class Object_141104800 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_141103CB0* mutable_field1();   // 0x00000001410ECD20
    Message_1410F5360* mutable_field2();   // 0x00000001410ECDB0

    Object_141104800();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141103CB0* field1_;
    Message_1410F5360* field2_;
};

// 0x00000001411049B0
bool Object_141104800::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_141103CB0 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014110CF50(input, mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_1410F5360 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_000000014110A900(input, mutable_field2()));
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
