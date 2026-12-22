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

struct Msg_14118E2B0;
bool sub_000000014118E2B0(::google::protobuf::io::CodedInputStream* input, Msg_14118E2B0* value);   // 0x000000014118E2B0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140C356E0(void* pMessage);   // 0x0000000140C356E0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001411200A0(void* pMessage);   // 0x00000001411200A0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_00000001412AA480(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x00000001412AA480
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1412AA480
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001412AA480(this, input);
    }
};
void* sub_0000000141205A90(void* pField);   // 0x0000000141205A90
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60
bool sub_000000014123FD00(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x000000014123FD00
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14123FD00
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_000000014123FD00(this, input);
    }
};
void* sub_0000000141202460(void* pMessage);   // 0x0000000141202460
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141203360
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_14118E2B0* field1_;   // 0x18
    Msg_14118E2B0* field2_;   // 0x20
    ::google::protobuf::string* field3_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Msg_1412AA480> field4_;   // 0x30
    ::google::protobuf::uint64 field6_;   // 0x48
    Msg_14123FD00* field8_;   // 0x50
    ::google::protobuf::uint32 field7_;   // 0x58

    inline Msg_14118E2B0* mutable_field1() { return static_cast<Msg_14118E2B0*>(sub_0000000140C356E0(this)); }
    inline Msg_14118E2B0* mutable_field2() { return static_cast<Msg_14118E2B0*>(sub_00000001411200A0(this)); }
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
    inline Msg_1412AA480* add_field4() { return static_cast<Msg_1412AA480*>(sub_0000000141205A90(&field4_)); }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000020u; }
    inline Msg_14123FD00* mutable_field8() { return static_cast<Msg_14123FD00*>(sub_0000000141202460(this)); }
};

// 0x0000000141203360
bool sub_0000000141203360(Message_141203360* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_000000014118E2B0(input, pThis->mutable_field1()));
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
          DO_(sub_000000014118E2B0(input, pThis->mutable_field2()));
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
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // field 4 (msg)
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->add_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // field 6 (UInt64)
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field6_))));
          pThis->set_has_field6();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(61)) goto parse_field7;
        break;
      }

      // field 7 (Fixed32)
      case 7: {
        if (tag == 61) {
         parse_field7:
          DO_((sub_0000000140753F60(input, &pThis->field7_)));
          pThis->set_has_field7();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // field 8 (msg)
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field8()));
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
