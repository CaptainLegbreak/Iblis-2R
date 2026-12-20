// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class ProtoString_1413B9650;
bool sub_0000000140A7CB80(::google::protobuf::io::CodedInputStream* pInput, ProtoString_1413B9650* pValue);   // 0x0000000140A7CB80
class Message_141209160;
bool sub_00000001412795B0(::google::protobuf::io::CodedInputStream* input, Message_141209160* value);   // 0x00000001412795B0

// the message whose vtable at slot 0 has 0x0000000141273770 (its deleting destructor)
class Object_141273770 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    ProtoString_1413B9650* mutable_field1();   // 0x0000000141128FE0
    inline const ::google::protobuf::string& field1() const {
      return *reinterpret_cast<const ::google::protobuf::string*>(field1_);
    }
    Message_141209160* mutable_field2();   // 0x0000000141129080
    Message_141209160* mutable_field3();   // 0x0000000141129130

    Object_141273770();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ProtoString_1413B9650* field1_;
    Message_141209160* field2_;
    Message_141209160* field3_;
};

// 0x00000001412739E0
bool Object_141273770::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional ProtoString_1413B9650 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_0000000140A7CB80(input, mutable_field1()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field1(), ::google::protobuf::internal::WireFormat::PARSE, "field1"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_141209160 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_00000001412795B0(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_141209160 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_00000001412795B0(input, mutable_field3()));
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
