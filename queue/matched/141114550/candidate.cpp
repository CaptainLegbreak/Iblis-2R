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

::google::protobuf::string* sub_00000001410A48B0(void* pMessage);   // 0x00000001410A48B0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141111B80;
bool sub_0000000141111B80(::google::protobuf::io::CodedInputStream* input, Msg_141111B80* value);   // 0x0000000141111B80
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141113010(void* pMessage);   // 0x0000000141113010
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141114550
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    ::google::protobuf::string* field1_;   // 0x18
    Msg_141111B80* field2_;   // 0x20

    inline ::google::protobuf::string* mutable_field1() { return sub_00000001410A48B0(this); }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline Msg_141111B80* mutable_field2() {
      set_has_field2();
      if (field2_ == NULL) {
        void* pMemory = GetAllocator()->Allocate(0x60, 16);
        field2_ = pMemory == NULL ? NULL : static_cast<Msg_141111B80*>(sub_0000000141113010(pMemory));
      }
      return field2_;
    }
};

// 0x0000000141114550
bool sub_0000000141114550(Message_141114550* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (string)
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field1()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field1(), ::google::protobuf::internal::WireFormat::PARSE, "field1"));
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
          DO_(sub_0000000141111B80(input, pThis->mutable_field2()));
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
