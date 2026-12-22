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

bool sub_0000000141238180(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x0000000141238180
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141238180
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_0000000141238180(this, input);
    }
};
void* sub_0000000141239B70(void* pField);   // 0x0000000141239B70
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140735EB0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000140735EB0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140736280(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000140736280
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141238E60
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Msg_141238180> field1_;   // 0x18
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field2_;   // 0x30
    char aUnknown040[0x48 - 0x40];
    ::google::protobuf::string* field3_;   // 0x48

    inline Msg_141238180* add_field1() { return static_cast<Msg_141238180*>(sub_0000000141239B70(&field1_)); }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline ::google::protobuf::string* mutable_field3() {
      set_has_field3();
      if (field3_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field3_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field3_;
    }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
};

// 0x0000000141238E60
bool sub_0000000141238E60(Message_141238E60* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->add_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_field1;
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // field 2 (prim)
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_((sub_0000000140736280(input, &pThis->field2_)));
        } else if (tag == 16) {
          DO_((sub_0000000140735EB0(1, 18, input, &pThis->field2_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // field 3 (string)
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field3()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field3(), ::google::protobuf::internal::WireFormat::PARSE, "field3"));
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
