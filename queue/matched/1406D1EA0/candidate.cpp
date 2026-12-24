// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_1406D9250;
bool sub_00000001406A33C0(::google::protobuf::io::CodedInputStream* input, Message_1406D9250* value);   // 0x00000001406A33C0
class Message_1406CDCF0;
bool sub_00000001406B4DF0(::google::protobuf::io::CodedInputStream* input, Message_1406CDCF0* value);   // 0x00000001406B4DF0
class Message_1406CFE60;
bool sub_00000001406B4F10(::google::protobuf::io::CodedInputStream* input, Message_1406CFE60* value);   // 0x00000001406B4F10
bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250

// the message whose vtable at slot 0 has 0x00000001406D1CA0 (its deleting destructor)
class Object_1406D1CA0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_1406D9250* mutable_field1();   // 0x00000001406A8DE0
    Message_1406CDCF0* mutable_field2();   // 0x0000000140498F70
    Message_1406CFE60* mutable_field3();   // 0x0000000140499030

    Object_1406D1CA0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1406D9250* field1_;
    Message_1406CDCF0* field2_;
    Message_1406CFE60* field3_;
    ::google::protobuf::uint32 field4_;
    ::google::protobuf::uint32 field5_;
};

// 0x00000001406D1EA0
bool Object_1406D1CA0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_1406D9250 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001406A33C0(input, mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_1406CDCF0 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_00000001406B4DF0(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_1406CFE60 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_00000001406B4F10(input, mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // optional uint32 field4 = 4;
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_((sub_00000001406A2250(input, &field4_)));
          set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional uint32 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((sub_00000001406A2250(input, &field5_)));
          set_has_field5();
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
