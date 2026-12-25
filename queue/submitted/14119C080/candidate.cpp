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

struct Msg_14110A390;
bool sub_000000014110A390(::google::protobuf::io::CodedInputStream* input, Msg_14110A390* value);   // 0x000000014110A390
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
namespace bgs { namespace protocol {
struct Identity
{
    void* mutable_account_id();   // 0x00000001410642B0
    // iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
};
} }
void* sub_0000000141070A90(void* pField);   // 0x0000000141070A90
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014119E350(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x000000014119E350
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014119E4A0(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x000000014119E4A0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141111A60;
bool sub_0000000141111A60(::google::protobuf::io::CodedInputStream* input, Msg_141111A60* value);   // 0x0000000141111A60
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014106A040(void* pField);   // 0x000000014106A040
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_14119C080
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_14110A390* field1_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Msg_14110A390> field2_;   // 0x20
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field3_;   // 0x38
    ::google::protobuf::RepeatedPtrField< Msg_141111A60> field4_;   // 0x48
    ::google::protobuf::uint64 field5_;   // 0x60

    inline Msg_14110A390* mutable_field1() { return static_cast<Msg_14110A390*>(reinterpret_cast<bgs::protocol::Identity*>(this)->mutable_account_id()); }
    inline Msg_14110A390* add_field2() { return static_cast<Msg_14110A390*>(sub_0000000141070A90(&field2_)); }
    inline Msg_141111A60* add_field4() { return static_cast<Msg_141111A60*>(sub_000000014106A040(&field4_)); }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
};

// 0x000000014119C080
bool sub_000000014119C080(Message_14119C080* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_000000014110A390(input, pThis->mutable_field1()));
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
          DO_(sub_000000014110A390(input, pThis->add_field2()));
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
          DO_((sub_000000014119E350(1, 29, input, &pThis->field3_)));
        } else if (tag == 26) {
          DO_((sub_000000014119E4A0(input, &pThis->field3_)));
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
          DO_(sub_0000000141111A60(input, pThis->add_field4()));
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
