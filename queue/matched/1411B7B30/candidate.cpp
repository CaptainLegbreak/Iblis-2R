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

struct Msg_1411C22D0;
bool sub_00000001411C22D0(::google::protobuf::io::CodedInputStream* input, Msg_1411C22D0* value);   // 0x00000001411C22D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140C35800(void* pMessage);   // 0x0000000140C35800
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60
bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x000000014071FC60
struct Msg_1411ADFF0;
bool sub_00000001411ADFF0(::google::protobuf::io::CodedInputStream* input, Msg_1411ADFF0* value);   // 0x00000001411ADFF0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001411B4B30(void* pMessage);   // 0x00000001411B4B30
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_1411B7B30
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_1411C22D0* field1_;   // 0x18
    ::google::protobuf::uint32 field2_;   // 0x20
    ::google::protobuf::uint32 field3_;   // 0x24
    ::google::protobuf::string* field4_;   // 0x28
    ::google::protobuf::string* field6_;   // 0x30
    ::google::protobuf::string* field7_;   // 0x38
    ::google::protobuf::int32 field5_;   // 0x40
    bool field9_;   // 0x44
    Msg_1411ADFF0* field8_;   // 0x48
    ::google::protobuf::string* field10_;   // 0x50
    ::google::protobuf::string* field11_;   // 0x58

    inline Msg_1411C22D0* mutable_field1() { return static_cast<Msg_1411C22D0*>(sub_0000000140C35800(this)); }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline ::google::protobuf::string* mutable_field4() {
      set_has_field4();
      if (field4_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field4_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field4_;
    }
    inline const ::google::protobuf::string& field4() const { return *field4_; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }
    inline ::google::protobuf::string* mutable_field6() {
      set_has_field6();
      if (field6_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field6_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field6_;
    }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000040u; }
    inline ::google::protobuf::string* mutable_field7() {
      set_has_field7();
      if (field7_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field7_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field7_;
    }
    inline const ::google::protobuf::string& field7() const { return *field7_; }
    inline Msg_1411ADFF0* mutable_field8() { return static_cast<Msg_1411ADFF0*>(sub_00000001411B4B30(this)); }
    inline void set_has_field9() { _has_bits_[0] |= 0x00000100u; }
    inline void set_has_field10() { _has_bits_[0] |= 0x00000200u; }
    inline ::google::protobuf::string* mutable_field10() {
      set_has_field10();
      if (field10_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field10_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field10_;
    }
    inline const ::google::protobuf::string& field10() const { return *field10_; }
    inline void set_has_field11() { _has_bits_[0] |= 0x00000400u; }
    inline ::google::protobuf::string* mutable_field11() {
      set_has_field11();
      if (field11_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field11_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field11_;
    }
    inline const ::google::protobuf::string& field11() const { return *field11_; }
};

// 0x00000001411B7B30
bool sub_00000001411B7B30(Message_1411B7B30* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_00000001411C22D0(input, pThis->mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(21)) goto parse_field2;
        break;
      }

      // field 2 (Fixed32)
      case 2: {
        if (tag == 21) {
         parse_field2:
          DO_((sub_0000000140753F60(input, &pThis->field2_)));
          pThis->set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(29)) goto parse_field3;
        break;
      }

      // field 3 (Fixed32)
      case 3: {
        if (tag == 29) {
         parse_field3:
          DO_((sub_0000000140753F60(input, &pThis->field3_)));
          pThis->set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // field 4 (string)
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field4()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field4(), ::google::protobuf::internal::WireFormat::PARSE, "field4"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // field 5 (Int32o)
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((sub_000000014071FC60(input, &pThis->field5_)));
          pThis->set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // field 6 (string)
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field6()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field6(), ::google::protobuf::internal::WireFormat::PARSE, "field6"));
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
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, pThis->mutable_field7()));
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
          DO_(sub_00000001411ADFF0(input, pThis->mutable_field8()));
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

      // field 10 (string)
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field10()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field10(), ::google::protobuf::internal::WireFormat::PARSE, "field10"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // field 11 (string)
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, pThis->mutable_field11()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            pThis->field11(), ::google::protobuf::internal::WireFormat::PARSE, "field11"));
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
