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

struct Msg_14118DE90;
bool sub_000000014118DE90(::google::protobuf::io::CodedInputStream* input, Msg_14118DE90* value);   // 0x000000014118DE90
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140C60AA0(void* pMessage);   // 0x0000000140C60AA0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140C35770(void* pMessage);   // 0x0000000140C35770
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1411ADED0;
bool sub_00000001411ADED0(::google::protobuf::io::CodedInputStream* input, Msg_1411ADED0* value);   // 0x00000001411ADED0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001411A68D0(void* pMessage);   // 0x00000001411A68D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_1411FBBA0
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_14118DE90* field1_;   // 0x18
    Msg_14118DE90* field2_;   // 0x20
    Msg_1411ADED0* field3_;   // 0x28

    inline Msg_14118DE90* mutable_field1() { return static_cast<Msg_14118DE90*>(sub_0000000140C60AA0(this)); }
    inline Msg_14118DE90* mutable_field2() { return static_cast<Msg_14118DE90*>(sub_0000000140C35770(this)); }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline Msg_1411ADED0* mutable_field3() {
      set_has_field3();
      if (field3_ == NULL) {
        void* pMemory = GetAllocator()->Allocate(0x60, 16);
        field3_ = pMemory == NULL ? NULL : static_cast<Msg_1411ADED0*>(sub_00000001411A68D0(pMemory));
      }
      return field3_;
    }
};

// 0x00000001411FBBA0
bool sub_00000001411FBBA0(Message_1411FBBA0* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_000000014118DE90(input, pThis->mutable_field1()));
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
          DO_(sub_000000014118DE90(input, pThis->mutable_field2()));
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
          DO_(sub_00000001411ADED0(input, pThis->mutable_field3()));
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
