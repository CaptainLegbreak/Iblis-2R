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

struct Msg_141172C90;
bool sub_0000000141172C90(::google::protobuf::io::CodedInputStream* input, Msg_141172C90* value);   // 0x0000000141172C90
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141120BB0(void* pMessage);   // 0x0000000141120BB0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_14115E400
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_141172C90* field1_;   // 0x18

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline Msg_141172C90* mutable_field1() {
      set_has_field1();
      if (field1_ == NULL) {
        void* pMemory = GetAllocator()->Allocate(0x98, 16);
        field1_ = pMemory == NULL ? NULL : static_cast<Msg_141172C90*>(sub_0000000141120BB0(pMemory));
      }
      return field1_;
    }
};

// 0x000000014115E400
bool sub_000000014115E400(Message_14115E400* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_0000000141172C90(input, pThis->mutable_field1()));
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
