// A protobuf 2.6 message's MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

bool sub_0000000141222BC0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000141222BC0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000141222D10(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000141222D10
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14127A150;
bool sub_000000014127A150(::google::protobuf::io::CodedInputStream* input, Msg_14127A150* value);   // 0x000000014127A150
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014127A5F0(void* pField);   // 0x000000014127A5F0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141276C80
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field1_;   // 0x18
    char aUnknown028[0x30 - 0x28];
    ::google::protobuf::RepeatedPtrField< Msg_14127A150> field2_;   // 0x30
    ::google::protobuf::RepeatedPtrField< Msg_14127A150> field3_;   // 0x48
    ::google::protobuf::RepeatedPtrField< Msg_14127A150> field4_;   // 0x60

    inline Msg_14127A150* add_field2() { return static_cast<Msg_14127A150*>(sub_000000014127A5F0(&field2_)); }
    inline Msg_14127A150* add_field3() { return static_cast<Msg_14127A150*>(sub_000000014127A5F0(&field3_)); }
    inline Msg_14127A150* add_field4() { return static_cast<Msg_14127A150*>(sub_000000014127A5F0(&field4_)); }
};

// 0x0000000141276C80
bool sub_0000000141276C80(Message_141276C80* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (prim)
      case 1: {
        if (tag == 10) {
          DO_((sub_0000000141222D10(input, &pThis->field1_)));
        } else if (tag == 13) {
          DO_((sub_0000000141222BC0(1, 10, input, &pThis->field1_)));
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
          DO_(sub_000000014127A150(input, pThis->add_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // field 3 (msg)
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_000000014127A150(input, pThis->add_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // field 4 (msg)
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_000000014127A150(input, pThis->add_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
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
