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
struct Object_14126BE80
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014126C070
};
void* sub_0000000141270300(void* pField);   // 0x0000000141270300
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1411AC5C0;
bool sub_00000001411AC5C0(::google::protobuf::io::CodedInputStream* input, Msg_1411AC5C0* value);   // 0x00000001411AC5C0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001412703B0(void* pField);   // 0x00000001412703B0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60
struct Object_14126C9F0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014126CC80
};
void* sub_0000000141270460(void* pField);   // 0x0000000141270460
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
::google::protobuf::string* sub_0000000140690780(void* pField);   // 0x0000000140690780
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_14126DB40
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    ::google::protobuf::uint32 field1_;   // 0x18
    ::google::protobuf::uint32 field2_;   // 0x1C
    ::google::protobuf::uint64 field4_;   // 0x20
    ::google::protobuf::uint32 field3_;   // 0x28
    ::google::protobuf::uint32 field5_;   // 0x2C
    ::google::protobuf::RepeatedPtrField< Object_14126BE80> field7_;   // 0x30
    ::google::protobuf::uint32 field6_;   // 0x48
    bool field9_;   // 0x4C
    ::google::protobuf::uint64 field8_;   // 0x50
    ::google::protobuf::RepeatedPtrField< Msg_1411AC5C0> field10_;   // 0x58
    ::google::protobuf::string* field13_;   // 0x70
    ::google::protobuf::RepeatedPtrField< Object_14126C9F0> field14_;   // 0x78
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string> field15_;   // 0x90
    ::google::protobuf::uint32 field11_;   // 0xA8
    ::google::protobuf::uint32 field18_;   // 0xAC
    ::google::protobuf::string* field16_;   // 0xB0
    ::google::protobuf::string* field17_;   // 0xB8
    ::google::protobuf::string* field20_;   // 0xC0
    ::google::protobuf::uint32 field19_;   // 0xC8

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }
    inline Object_14126BE80* add_field7() { return static_cast<Object_14126BE80*>(sub_0000000141270300(&field7_)); }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000080u; }
    inline void set_has_field9() { _has_bits_[0] |= 0x00000100u; }
    inline Msg_1411AC5C0* add_field10() { return static_cast<Msg_1411AC5C0*>(sub_00000001412703B0(&field10_)); }
    inline void set_has_field11() { _has_bits_[0] |= 0x00000400u; }
    inline void set_has_field13() { _has_bits_[0] |= 0x00000800u; }
    inline ::google::protobuf::string* mutable_field13() {
      set_has_field13();
      if (field13_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field13_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field13_;
    }
    inline const ::google::protobuf::string& field13() const { return *field13_; }
    inline Object_14126C9F0* add_field14() { return static_cast<Object_14126C9F0*>(sub_0000000141270460(&field14_)); }
    inline ::google::protobuf::string* add_field15() { return sub_0000000140690780(&field15_); }
    inline int field15_size() const { return field15_.size(); }
    inline const ::google::protobuf::string& field15(int index) const { return field15_.Get(index); }
    inline void set_has_field16() { _has_bits_[0] |= 0x00004000u; }
    inline ::google::protobuf::string* mutable_field16() {
      set_has_field16();
      if (field16_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field16_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field16_;
    }
    inline const ::google::protobuf::string& field16() const { return *field16_; }
    inline void set_has_field17() { _has_bits_[0] |= 0x00008000u; }
    inline ::google::protobuf::string* mutable_field17() {
      set_has_field17();
      if (field17_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field17_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field17_;
    }
    inline const ::google::protobuf::string& field17() const { return *field17_; }
    inline void set_has_field18() { _has_bits_[0] |= 0x00010000u; }
    inline void set_has_field19() { _has_bits_[0] |= 0x00020000u; }
    inline void set_has_field20() { _has_bits_[0] |= 0x00040000u; }
    inline ::google::protobuf::string* mutable_field20() {
      set_has_field20();
      if (field20_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field20_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field20_;
    }
    inline const ::google::protobuf::string& field20() const { return *field20_; }
};

// 0x000000014126DB40
bool sub_000000014126DB40(Message_14126DB40* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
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
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // field 2 (UInt32)
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_((sub_0000000140711F50(input, &pThis->field2_)));
          pThis->set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // field 3 (UInt32)
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((sub_0000000140711F50(input, &pThis->field3_)));
          pThis->set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // field 4 (UInt64)
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field4_))));
          pThis->set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // field 5 (UInt32)
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((sub_0000000140711F50(input, &pThis->field5_)));
          pThis->set_has_field5();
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

      // field 7 (msg)
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->add_field7()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        if (input->ExpectTag(64)) goto parse_field8;
        break;
      }

      // field 8 (UInt64)
      case 8: {
        if (tag == 64) {
         parse_field8:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field8_))));
          pThis->set_has_field8();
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
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // field 10 (msg)
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(sub_00000001411AC5C0(input, pThis->add_field10()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        if (input->ExpectTag(93)) goto parse_field11;
        break;
      }

      // field 11 (Fixed32)
      case 11: {
        if (tag == 93) {
         parse_field11:
          DO_((sub_0000000140753F60(input, &pThis->field11_)));
          pThis->set_has_field11();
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
        if (input->ExpectTag(114)) goto parse_field14;
        break;
      }

      // field 14 (msg)
      case 14: {
        if (tag == 114) {
         parse_field14:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->add_field14()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(114)) goto parse_field14;
        if (input->ExpectTag(122)) goto parse_field15;
        break;
      }

      // field 15 (rstring)
      case 15: {
        if (tag == 122) {
         parse_field15:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->add_field15()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field15(pThis->field15_size() - 1), ::google::protobuf::internal::WireFormat::PARSE, "field15"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(122)) goto parse_field15;
        if (input->ExpectTag(130)) goto parse_field16;
        break;
      }

      // field 16 (string)
      case 16: {
        if (tag == 130) {
         parse_field16:
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, pThis->mutable_field16()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(138)) goto parse_field17;
        break;
      }

      // field 17 (string)
      case 17: {
        if (tag == 138) {
         parse_field17:
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, pThis->mutable_field17()));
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
        if (input->ExpectTag(152)) goto parse_field19;
        break;
      }

      // field 19 (UInt32)
      case 19: {
        if (tag == 152) {
         parse_field19:
          DO_((sub_0000000140711F50(input, &pThis->field19_)));
          pThis->set_has_field19();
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
