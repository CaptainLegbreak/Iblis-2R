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

enum Enum6_14075F160 {
  Enum6_14075F160_0 = 0,
  Enum6_14075F160_1 = 1,
  Enum6_14075F160_2 = 2,
  Enum6_14075F160_3 = 3,
  Enum6_14075F160_4 = 4,
  Enum6_14075F160_5 = 5,
  Enum6_14075F160_6 = 6,
  Enum6_14075F160_7 = 7,
  Enum6_14075F160_8 = 8,
  Enum6_14075F160_9 = 9
};
inline bool Enum6_14075F160_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
      return true;
    default:
      return false;
  }
}
enum Enum7_14075F160 {
  Enum7_14075F160_0 = 0,
  Enum7_14075F160_1 = 1,
  Enum7_14075F160_2 = 2,
  Enum7_14075F160_3 = 3,
  Enum7_14075F160_4 = 4
};
inline bool Enum7_14075F160_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
      return true;
    default:
      return false;
  }
}
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
struct Msg_140724790;
bool sub_0000000140724790(::google::protobuf::io::CodedInputStream* input, Msg_140724790* value);   // 0x0000000140724790
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140725700(void* pField);   // 0x0000000140725700
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1407249D0;
bool sub_00000001407249D0(::google::protobuf::io::CodedInputStream* input, Msg_1407249D0* value);   // 0x00000001407249D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140727B60(void* pMessage);   // 0x0000000140727B60
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1407248B0;
bool sub_00000001407248B0(::google::protobuf::io::CodedInputStream* input, Msg_1407248B0* value);   // 0x00000001407248B0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014075D320(void* pMessage);   // 0x000000014075D320
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014075DE20(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x000000014075DE20
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14075DE20
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_000000014075DE20(this, input);
    }
};
void* sub_000000014075D3C0(void* pMessage);   // 0x000000014075D3C0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_14075F160
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    ::google::protobuf::string* field2_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Msg_140724790> field3_;   // 0x20
    ::google::protobuf::uint32 field1_;   // 0x38
    Enum6_14075F160 field6_;   // 0x3C
    Msg_1407249D0* field4_;   // 0x40
    Msg_1407248B0* field5_;   // 0x48
    Msg_14075DE20* field8_;   // 0x50
    Enum7_14075F160 field7_;   // 0x58

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline ::google::protobuf::string* mutable_field2() {
      set_has_field2();
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline Msg_140724790* add_field3() { return static_cast<Msg_140724790*>(sub_0000000140725700(&field3_)); }
    inline Msg_1407249D0* mutable_field4() { return static_cast<Msg_1407249D0*>(sub_0000000140727B60(this)); }
    inline Msg_1407248B0* mutable_field5() { return static_cast<Msg_1407248B0*>(sub_000000014075D320(this)); }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }
    inline void set_field6(Enum6_14075F160 value) { assert(Enum6_14075F160_IsValid(value)); set_has_field6(); field6_ = value; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000040u; }
    inline void set_field7(Enum7_14075F160 value) { assert(Enum7_14075F160_IsValid(value)); set_has_field7(); field7_ = value; }
    inline Msg_14075DE20* mutable_field8() { return static_cast<Msg_14075DE20*>(sub_000000014075D3C0(this)); }
};

// 0x000000014075F160
bool sub_000000014075F160(Message_14075F160* pThis, ::google::protobuf::io::CodedInputStream* input)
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

      // field 2 (string)
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field2()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field2(), ::google::protobuf::internal::WireFormat::PARSE, "field2"));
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
          DO_(sub_0000000140724790(input, pThis->add_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // field 4 (msg)
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_00000001407249D0(input, pThis->mutable_field4()));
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
          DO_(sub_00000001407248B0(input, pThis->mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // field 6 (enum)
      case 6: {
        if (tag == 48) {
         parse_field6:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Enum6_14075F160_IsValid(value)) {
            pThis->set_field6(static_cast< Enum6_14075F160 >(value));
          } else {
            pThis->_unknown_fields_.AddVarint(6, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // field 7 (enum)
      case 7: {
        if (tag == 56) {
         parse_field7:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Enum7_14075F160_IsValid(value)) {
            pThis->set_field7(static_cast< Enum7_14075F160 >(value));
          } else {
            pThis->_unknown_fields_.AddVarint(7, value);
          }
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
