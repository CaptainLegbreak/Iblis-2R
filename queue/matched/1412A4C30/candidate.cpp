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

bool sub_0000000140A6C3F0(::google::protobuf::io::CodedInputStream* input, double* value);   // 0x0000000140A6C3F0
struct Msg_14129ED90;
bool sub_000000014129ED90(::google::protobuf::io::CodedInputStream* input, Msg_14129ED90* value);   // 0x000000014129ED90
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001412A3F00(void* pMessage);   // 0x00000001412A3F00
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001412A3F90(void* pMessage);   // 0x00000001412A3F90
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct ExtensionSet_1412A5CC0
{
    char aData[0x28];
};
bool sub_0000000140AB2A90(ExtensionSet_1412A5CC0* pSet, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, const void* pDefault, ::google::protobuf::UnknownFieldSet* unknown_fields);   // 0x0000000140AB2A90
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_1412A4C30
{
    const void* pVtbl;   // 0x00
    ExtensionSet_1412A5CC0 _extensions_;   // 0x08
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x30
    ::google::protobuf::uint32 _has_bits_[1];   // 0x38
    int _cached_size_;
    double field1_;   // 0x40
    Msg_14129ED90* field2_;   // 0x48
    Msg_14129ED90* field3_;   // 0x50
    ::google::protobuf::string* field4_;   // 0x58
    ::google::protobuf::string* field5_;   // 0x60
    ::google::protobuf::string* field6_;   // 0x68
    ::google::protobuf::uint64 field7_;   // 0x70
    ::google::protobuf::uint64 field8_;   // 0x78

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline Msg_14129ED90* mutable_field2() { return static_cast<Msg_14129ED90*>(sub_00000001412A3F00(this)); }
    inline Msg_14129ED90* mutable_field3() { return static_cast<Msg_14129ED90*>(sub_00000001412A3F90(this)); }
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
    inline ::google::protobuf::string* mutable_field5() {
      set_has_field5();
      if (field5_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field5_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field5_;
    }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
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
    inline void set_has_field8() { _has_bits_[0] |= 0x00000080u; }
    static Message_1412A4C30* default_instance_;   // 0x0000000141E10488
};

// 0x00000001412A4C30
bool sub_00000001412A4C30(Message_1412A4C30* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (Double)
      case 1: {
        if (tag == 9) {
          DO_((sub_0000000140A6C3F0(input, &pThis->field1_)));
          pThis->set_has_field1();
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
          DO_(sub_000000014129ED90(input, pThis->mutable_field2()));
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
          DO_(sub_000000014129ED90(input, pThis->mutable_field3()));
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
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // field 7 (UInt64)
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field7_))));
          pThis->set_has_field7();
        } else {
          goto handle_unusual;
        }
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
        if ((800u <= tag && tag < 80000u)) {
          DO_(sub_0000000140AB2A90(&pThis->_extensions_, tag, input, Message_1412A4C30::default_instance_, &pThis->_unknown_fields_));
          continue;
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
