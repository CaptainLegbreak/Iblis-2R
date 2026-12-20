// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class sub_000000014073F6D0_Object;
bool sub_0000000140724C10(::google::protobuf::io::CodedInputStream* input, sub_000000014073F6D0_Object* value);   // 0x0000000140724C10
// iblis: differs Message_14073FB60 and sub_000000014073F6D0_Object are one message: the reader reads what mutable_x() returns
class Message_14072B450;
bool sub_0000000140716E00(::google::protobuf::io::CodedInputStream* input, Message_14072B450* value);   // 0x0000000140716E00
// iblis: differs Message_140750000 and Message_14072B450 are one message: the reader reads what mutable_x() returns
class Message_14072B500;
bool sub_0000000140716F20(::google::protobuf::io::CodedInputStream* input, Message_14072B500* value);   // 0x0000000140716F20
// iblis: differs Message_140756570 and Message_14072B500 are one message: the reader reads what mutable_x() returns
class Sub_14072B5C0;
bool sub_0000000140717040(::google::protobuf::io::CodedInputStream* input, Sub_14072B5C0* value);   // 0x0000000140717040
// iblis: differs Message_140717040 and Sub_14072B5C0 are one message: the reader reads what mutable_x() returns

// the message whose vtable at slot 0 has 0x000000014072BD30 (its deleting destructor)
class Object_14072BD30 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    sub_000000014073F6D0_Object* mutable_field1();   // 0x000000014072B3E0
    Message_14072B450* mutable_field2();   // 0x000000014072B450
    Message_14072B500* mutable_field3();   // 0x000000014072B500
    Sub_14072B5C0* mutable_field4();   // 0x000000014072B5C0

    Object_14072BD30();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    sub_000000014073F6D0_Object* field1_;
    Message_14072B450* field2_;
    Message_14072B500* field3_;
    Sub_14072B5C0* field4_;
    ::google::protobuf::uint64 field5_;
};

// 0x000000014072BF80
bool Object_14072BD30::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional sub_000000014073F6D0_Object field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_0000000140724C10(input, mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_14072B450 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_0000000140716E00(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_14072B500 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_0000000140716F20(input, mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Sub_14072B5C0 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_0000000140717040(input, mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional uint64 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field5_)));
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
