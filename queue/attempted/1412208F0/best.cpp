// A protobuf 2.6 message's MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

struct Msg_14118E940;
bool sub_000000014118E940(::google::protobuf::io::CodedInputStream* input, Msg_14118E940* value);   // 0x000000014118E940
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001410E8580(void* pMessage);   // 0x00000001410E8580
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001410F4D70(void* pField);   // 0x00000001410F4D70
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000141222BC0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000141222BC0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000141222D10(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000141222D10
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141196120;
bool sub_0000000141196120(::google::protobuf::io::CodedInputStream* input, Msg_141196120* value);   // 0x0000000141196120
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001410EE320(void* pField);   // 0x00000001410EE320
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_1412208F0
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_14118E940* field1_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Msg_14118E940> field2_;   // 0x20
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field3_;   // 0x38
    ::google::protobuf::RepeatedPtrField< Msg_141196120> field4_;   // 0x48
    ::google::protobuf::uint64 field5_;   // 0x60

    inline Msg_14118E940* mutable_field1() { return static_cast<Msg_14118E940*>(sub_00000001410E8580(this)); }
    inline Msg_14118E940* add_field2() { return static_cast<Msg_14118E940*>(sub_00000001410F4D70(&field2_)); }
    inline Msg_141196120* add_field4() { return static_cast<Msg_141196120*>(sub_00000001410EE320(&field4_)); }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
};

// 0x00000001412208F0
bool sub_00000001412208F0(Message_1412208F0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (msg)
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014118E940(input, pThis->mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // field 2 (msg)
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_000000014118E940(input, pThis->add_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        if (input->ExpectTag(29)) goto parse_field3;
        break;
      }

      // field 3 (prim)
      case 3: {
        if (tag == 29) {
         parse_field3:
          DO_((sub_0000000141222BC0(1, 29, input, &pThis->field3_)));
        } else if (tag == 26) {
          DO_((sub_0000000141222D10(input, &pThis->field3_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(29)) goto parse_field3;
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // field 4 (msg)
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_0000000141196120(input, pThis->add_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // field 5 (UInt64)
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field5_))));
          pThis->set_has_field5();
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
              input, tag, &pThis->_unknown_fields_));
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
