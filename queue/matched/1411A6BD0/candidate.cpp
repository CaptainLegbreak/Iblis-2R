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

enum Enum4_1411A6BD0 {
  Enum4_1411A6BD0_1 = 1,
  Enum4_1411A6BD0_3 = 3,
  Enum4_1411A6BD0_4 = 4
};
inline bool Enum4_1411A6BD0_IsValid(int value) {
  switch(value) {
    case 1:
    case 3:
    case 4:
      return true;
    default:
      return false;
  }
}
struct Msg_1411AD4B0;
bool sub_00000001411AD4B0(::google::protobuf::io::CodedInputStream* input, Msg_1411AD4B0* value);   // 0x00000001411AD4B0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141103540(void* pMessage);   // 0x0000000141103540
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1411ACDC0;
bool sub_00000001411ACDC0(::google::protobuf::io::CodedInputStream* input, Msg_1411ACDC0* value);   // 0x00000001411ACDC0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141199CE0(void* pMessage);   // 0x0000000141199CE0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1411AC9B0;
bool sub_00000001411AC9B0(::google::protobuf::io::CodedInputStream* input, Msg_1411AC9B0* value);   // 0x00000001411AC9B0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140C31730(void* pField);   // 0x0000000140C31730
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
struct Msg_1411AD940;
bool sub_00000001411AD940(::google::protobuf::io::CodedInputStream* input, Msg_1411AD940* value);   // 0x00000001411AD940
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141199EF0(void* pMessage);   // 0x0000000141199EF0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_1411A6BD0
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_1411AD4B0* field1_;   // 0x18
    Msg_1411ACDC0* field2_;   // 0x20
    ::google::protobuf::string* field3_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Msg_1411AC9B0> field5_;   // 0x30
    Enum4_1411A6BD0 field4_;   // 0x48
    ::google::protobuf::uint32 field6_;   // 0x4C

    inline Msg_1411AD4B0* mutable_field1() { return static_cast<Msg_1411AD4B0*>(sub_0000000141103540(this)); }
    inline Msg_1411ACDC0* mutable_field2() { return static_cast<Msg_1411ACDC0*>(sub_0000000141199CE0(this)); }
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
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_field4(Enum4_1411A6BD0 value) { assert(Enum4_1411A6BD0_IsValid(value)); set_has_field4(); field4_ = value; }
    inline Msg_1411AC9B0* add_field5() { return static_cast<Msg_1411AC9B0*>(sub_0000000140C31730(&field5_)); }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }
    inline Msg_1411AD940* mutable_field110() { return static_cast<Msg_1411AD940*>(sub_0000000141199EF0(this)); }
};

// 0x00000001411A6BD0
bool sub_00000001411A6BD0(Message_1411A6BD0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (msg)
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001411AD4B0(input, pThis->mutable_field1()));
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
          DO_(sub_00000001411ACDC0(input, pThis->mutable_field2()));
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
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // field 4 (enum)
      case 4: {
        if (tag == 32) {
         parse_field4:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Enum4_1411A6BD0_IsValid(value)) {
            pThis->set_field4(static_cast< Enum4_1411A6BD0 >(value));
          } else {
            pThis->_unknown_fields_.AddVarint(4, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // field 5 (msg)
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_00000001411AC9B0(input, pThis->add_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // field 6 (UInt32)
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_((sub_0000000140711F50(input, &pThis->field6_)));
          pThis->set_has_field6();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(882)) goto parse_field110;
        break;
      }

      // field 110 (msg)
      case 110: {
        if (tag == 882) {
         parse_field110:
          DO_(sub_00000001411AD940(input, pThis->mutable_field110()));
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
