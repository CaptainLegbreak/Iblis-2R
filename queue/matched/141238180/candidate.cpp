// A protobuf 2.6 message's MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
// the varint and limit functions of coded_stream.cc are inlined at every sub-message here
#define inline __forceinline
#include "google/protobuf/io/coded_stream_ltcg.h"
#undef inline
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
struct Object_1412B4490
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001412B4790
};
void* sub_0000000141236080(void* pMessage);   // 0x0000000141236080
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Message_141236D50
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x0000000141236D50
};
void* sub_0000000141236150(void* pMessage);   // 0x0000000141236150
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141238180
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Object_1412B4490* field2_;   // 0x18
    Message_141236D50* field3_;   // 0x20
    ::google::protobuf::uint32 field1_;   // 0x28

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline Object_1412B4490* mutable_field2() { return static_cast<Object_1412B4490*>(sub_0000000141236080(this)); }
    inline Message_141236D50* mutable_field3() { return static_cast<Message_141236D50*>(sub_0000000141236150(this)); }
};

// 0x0000000141238180
bool sub_0000000141238180(Message_141238180* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (UInt32)
      case 1: {
        if (tag == 8) {
          DO_((sub_0000000140711F50(input, &pThis->field1_)));
          pThis->set_has_field1();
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
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // field 3 (msg)
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field3()));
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
