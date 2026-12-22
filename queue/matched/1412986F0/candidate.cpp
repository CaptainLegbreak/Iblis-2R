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

struct Msg_141199900;
bool sub_0000000141199900(::google::protobuf::io::CodedInputStream* input, Msg_141199900* value);   // 0x0000000141199900
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014111FB90(void* pField);   // 0x000000014111FB90
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct ExtensionSet_1412A5CC0
{
    char aData[0x28];
};
bool sub_0000000140AB2A90(ExtensionSet_1412A5CC0* pSet, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, const void* pDefault, ::google::protobuf::UnknownFieldSet* unknown_fields);   // 0x0000000140AB2A90
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_1412986F0
{
    const void* pVtbl;   // 0x00
    ExtensionSet_1412A5CC0 _extensions_;   // 0x08
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x30
    ::google::protobuf::uint32 _has_bits_[1];   // 0x38
    int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Msg_141199900> field1_;   // 0x40

    inline Msg_141199900* add_field1() { return static_cast<Msg_141199900*>(sub_000000014111FB90(&field1_)); }
    static Message_1412986F0* default_instance_;   // 0x0000000141E10428
};

// 0x00000001412986F0
bool sub_00000001412986F0(Message_1412986F0* pThis, ::google::protobuf::io::CodedInputStream* input)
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
         parse_field1:
          DO_(sub_0000000141199900(input, pThis->add_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_field1;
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
        if ((800u <= tag && tag < 80000u)) {
          DO_(sub_0000000140AB2A90(&pThis->_extensions_, tag, input, Message_1412986F0::default_instance_, &pThis->_unknown_fields_));
          continue;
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
