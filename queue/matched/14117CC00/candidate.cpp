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

enum Enum12_14117CC00 {
  Enum12_14117CC00_0 = 0,
  Enum12_14117CC00_1 = 1,
  Enum12_14117CC00_2 = 2,
  Enum12_14117CC00_3 = 3,
  Enum12_14117CC00_4 = 4,
  Enum12_14117CC00_5 = 5,
  Enum12_14117CC00_6 = 6,
  Enum12_14117CC00_7 = 7
};
inline bool Enum12_14117CC00_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
      return true;
    default:
      return false;
  }
}
struct Msg_14118F770;
bool sub_000000014118F770(::google::protobuf::io::CodedInputStream* input, Msg_14118F770* value);   // 0x000000014118F770
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141191A20(void* pField);   // 0x0000000141191A20
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
struct Msg_14118F9A0;
bool sub_000000014118F9A0(::google::protobuf::io::CodedInputStream* input, Msg_14118F9A0* value);   // 0x000000014118F9A0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001411708A0(void* pMessage);   // 0x00000001411708A0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_14117CC00
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Msg_14118F770> field3_;   // 0x18
    ::google::protobuf::string* field5_;   // 0x30
    ::google::protobuf::uint32 field4_;   // 0x38
    ::google::protobuf::uint32 field6_;   // 0x3C
    ::google::protobuf::string* field7_;   // 0x40
    ::google::protobuf::string* field8_;   // 0x48
    bool field9_;   // 0x50
    bool field10_;   // 0x51
    bool field11_;   // 0x52
    bool field14_;   // 0x53
    Enum12_14117CC00 field12_;   // 0x54
    ::google::protobuf::string* field13_;   // 0x58
    ::google::protobuf::uint32 field18_;   // 0x60
    bool field15_;   // 0x64
    bool field17_;   // 0x65
    bool field21_;   // 0x66
    ::google::protobuf::string* field19_;   // 0x68
    ::google::protobuf::string* field20_;   // 0x70
    Msg_14118F9A0* field22_;   // 0x78

    inline Msg_14118F770* add_field3() { return static_cast<Msg_14118F770*>(sub_0000000141191A20(&field3_)); }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000004u; }
    inline ::google::protobuf::string* mutable_field5() {
      set_has_field5();
      if (field5_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field5_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field5_;
    }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000010u; }
    inline ::google::protobuf::string* mutable_field7() {
      set_has_field7();
      if (field7_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field7_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field7_;
    }
    inline const ::google::protobuf::string& field7() const { return *field7_; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000020u; }
    inline ::google::protobuf::string* mutable_field8() {
      set_has_field8();
      if (field8_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field8_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field8_;
    }
    inline const ::google::protobuf::string& field8() const { return *field8_; }
    inline void set_has_field9() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field10() { _has_bits_[0] |= 0x00000080u; }
    inline void set_has_field11() { _has_bits_[0] |= 0x00000100u; }
    inline void set_has_field12() { _has_bits_[0] |= 0x00000200u; }
    inline void set_field12(Enum12_14117CC00 value) { assert(Enum12_14117CC00_IsValid(value)); set_has_field12(); field12_ = value; }
    inline void set_has_field13() { _has_bits_[0] |= 0x00000400u; }
    inline ::google::protobuf::string* mutable_field13() {
      set_has_field13();
      if (field13_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field13_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field13_;
    }
    inline const ::google::protobuf::string& field13() const { return *field13_; }
    inline void set_has_field14() { _has_bits_[0] |= 0x00000800u; }
    inline void set_has_field15() { _has_bits_[0] |= 0x00001000u; }
    inline void set_has_field17() { _has_bits_[0] |= 0x00002000u; }
    inline void set_has_field18() { _has_bits_[0] |= 0x00004000u; }
    inline void set_has_field19() { _has_bits_[0] |= 0x00008000u; }
    inline ::google::protobuf::string* mutable_field19() {
      set_has_field19();
      if (field19_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field19_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field19_;
    }
    inline const ::google::protobuf::string& field19() const { return *field19_; }
    inline void set_has_field20() { _has_bits_[0] |= 0x00010000u; }
    inline ::google::protobuf::string* mutable_field20() {
      set_has_field20();
      if (field20_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field20_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field20_;
    }
    inline const ::google::protobuf::string& field20() const { return *field20_; }
    inline void set_has_field21() { _has_bits_[0] |= 0x00020000u; }
    inline Msg_14118F9A0* mutable_field22() { return static_cast<Msg_14118F9A0*>(sub_00000001411708A0(this)); }
};

// 0x000000014117CC00
bool sub_000000014117CC00(Message_14117CC00* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 3 (msg)
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_000000014118F770(input, pThis->add_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(37)) goto parse_field4;
        break;
      }

      // field 4 (Fixed32)
      case 4: {
        if (tag == 37) {
         parse_field4:
          DO_((sub_0000000140753F60(input, &pThis->field4_)));
          pThis->set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // field 5 (string)
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field5()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field5(), ::google::protobuf::internal::WireFormat::PARSE, "field5"));
        } else {
          goto handle_unusual;
        }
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
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // field 7 (string)
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field7()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field7(), ::google::protobuf::internal::WireFormat::PARSE, "field7"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // field 8 (string)
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field8()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field8(), ::google::protobuf::internal::WireFormat::PARSE, "field8"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_field9;
        break;
      }

      // field 9 (Bool)
      case 9: {
        if (tag == 72) {
         parse_field9:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field9_))));
          pThis->set_has_field9();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_field10;
        break;
      }

      // field 10 (Bool)
      case 10: {
        if (tag == 80) {
         parse_field10:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field10_))));
          pThis->set_has_field10();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(88)) goto parse_field11;
        break;
      }

      // field 11 (Bool)
      case 11: {
        if (tag == 88) {
         parse_field11:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field11_))));
          pThis->set_has_field11();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(96)) goto parse_field12;
        break;
      }

      // field 12 (enum)
      case 12: {
        if (tag == 96) {
         parse_field12:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Enum12_14117CC00_IsValid(value)) {
            pThis->set_field12(static_cast< Enum12_14117CC00 >(value));
          } else {
            pThis->_unknown_fields_.AddVarint(12, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(106)) goto parse_field13;
        break;
      }

      // field 13 (string)
      case 13: {
        if (tag == 106) {
         parse_field13:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field13()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field13(), ::google::protobuf::internal::WireFormat::PARSE, "field13"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(112)) goto parse_field14;
        break;
      }

      // field 14 (Bool)
      case 14: {
        if (tag == 112) {
         parse_field14:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field14_))));
          pThis->set_has_field14();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(120)) goto parse_field15;
        break;
      }

      // field 15 (Bool)
      case 15: {
        if (tag == 120) {
         parse_field15:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field15_))));
          pThis->set_has_field15();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(136)) goto parse_field17;
        break;
      }

      // field 17 (Bool)
      case 17: {
        if (tag == 136) {
         parse_field17:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field17_))));
          pThis->set_has_field17();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(144)) goto parse_field18;
        break;
      }

      // field 18 (UInt32)
      case 18: {
        if (tag == 144) {
         parse_field18:
          DO_((sub_0000000140711F50(input, &pThis->field18_)));
          pThis->set_has_field18();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(154)) goto parse_field19;
        break;
      }

      // field 19 (string)
      case 19: {
        if (tag == 154) {
         parse_field19:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field19()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field19(), ::google::protobuf::internal::WireFormat::PARSE, "field19"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(162)) goto parse_field20;
        break;
      }

      // field 20 (string)
      case 20: {
        if (tag == 162) {
         parse_field20:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field20()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field20(), ::google::protobuf::internal::WireFormat::PARSE, "field20"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(168)) goto parse_field21;
        break;
      }

      // field 21 (Bool)
      case 21: {
        if (tag == 168) {
         parse_field21:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field21_))));
          pThis->set_has_field21();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(178)) goto parse_field22;
        break;
      }

      // field 22 (msg)
      case 22: {
        if (tag == 178) {
         parse_field22:
          DO_(sub_000000014118F9A0(input, pThis->mutable_field22()));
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
