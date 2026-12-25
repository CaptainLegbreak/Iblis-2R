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
    void* mutable_game_account_id();   // 0x000000014109A180
    // iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
};
} }
bool sub_000000014119E350(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x000000014119E350
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014119E4A0(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x000000014119E4A0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141111A60;
bool sub_0000000141111A60(::google::protobuf::io::CodedInputStream* input, Msg_141111A60* value);   // 0x0000000141111A60
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014106A040(void* pField);   // 0x000000014106A040
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141199460
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_14110A390* field1_;   // 0x18
    Msg_14110A390* field2_;   // 0x20
    ::google::protobuf::uint64 field3_;   // 0x28
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field4_;   // 0x30
    ::google::protobuf::RepeatedPtrField< Msg_141111A60> field6_;   // 0x40

    inline Msg_14110A390* mutable_field1() { return static_cast<Msg_14110A390*>(reinterpret_cast<bgs::protocol::Identity*>(this)->mutable_account_id()); }
    inline Msg_14110A390* mutable_field2() { return static_cast<Msg_14110A390*>(reinterpret_cast<bgs::protocol::Identity*>(this)->mutable_game_account_id()); }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline Msg_141111A60* add_field6() { return static_cast<Msg_141111A60*>(sub_000000014106A040(&field6_)); }
};

// 0x0000000141199460
bool sub_0000000141199460(Message_141199460* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_000000014110A390(input, pThis->mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // field 3 (UInt64)
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field3_))));
          pThis->set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(37)) goto parse_field4;
        break;
      }

      // field 4 (prim)
      case 4: {
        if (tag == 37) {
         parse_field4:
          DO_((sub_000000014119E350(1, 37, input, &pThis->field4_)));
        } else if (tag == 34) {
          DO_((sub_000000014119E4A0(input, &pThis->field4_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(37)) goto parse_field4;
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // field 6 (msg)
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_0000000141111A60(input, pThis->add_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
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
