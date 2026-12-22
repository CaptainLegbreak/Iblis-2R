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

bool sub_0000000140A6C3F0(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint64* value);   // 0x0000000140A6C3F0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
static __forceinline bool ReadDouble(::google::protobuf::io::CodedInputStream* input, double* value)
{
    ::google::protobuf::uint64 temp;
    if (!sub_0000000140A6C3F0(input, &temp)) return false;
    *value = ::google::protobuf::internal::WireFormatLite::DecodeDouble(temp);
    return true;
}
::google::protobuf::string* sub_00000001411450E0(void* pMessage);   // 0x00000001411450E0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14118E940;
bool sub_000000014118E940(::google::protobuf::io::CodedInputStream* input, Msg_14118E940* value);   // 0x000000014118E940
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141145180(void* pMessage);   // 0x0000000141145180
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141197AF0
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    ::google::protobuf::int64 field3_;   // 0x18
    double field4_;   // 0x20
    ::google::protobuf::string* field5_;   // 0x28
    ::google::protobuf::string* field6_;   // 0x30
    ::google::protobuf::string* field7_;   // 0x38
    ::google::protobuf::string* field8_;   // 0x40
    ::google::protobuf::uint64 field9_;   // 0x48
    Msg_14118E940* field10_;   // 0x50
    bool field2_;   // 0x58

    inline void set_has_field2() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000008u; }
    inline ::google::protobuf::string* mutable_field5() {
      set_has_field5();
      if (field5_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field5_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field5_;
    }
    inline const ::google::protobuf::string& field5() const { return *field5_; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000010u; }
    inline ::google::protobuf::string* mutable_field6() {
      set_has_field6();
      if (field6_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field6_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field6_;
    }
    inline const ::google::protobuf::string& field6() const { return *field6_; }
    inline ::google::protobuf::string* mutable_field7() { return sub_00000001411450E0(this); }
    inline const ::google::protobuf::string& field7() const { return *field7_; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000040u; }
    inline ::google::protobuf::string* mutable_field8() {
      set_has_field8();
      if (field8_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field8_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field8_;
    }
    inline const ::google::protobuf::string& field8() const { return *field8_; }
    inline void set_has_field9() { _has_bits_[0] |= 0x00000080u; }
    inline Msg_14118E940* mutable_field10() { return static_cast<Msg_14118E940*>(sub_0000000141145180(this)); }
};

// 0x0000000141197AF0
bool sub_0000000141197AF0(Message_141197AF0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 2 (Bool)
      case 2: {
        if (tag == 16) {
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field2_))));
          pThis->set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // field 3 (Int64)
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::int64, ::google::protobuf::internal::WireFormatLite::TYPE_INT64>(
                 input, &pThis->field3_))));
          pThis->set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(33)) goto parse_field4;
        break;
      }

      // field 4 (DoubleT)
      case 4: {
        if (tag == 33) {
         parse_field4:
          DO_((ReadDouble(input, &pThis->field4_)));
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
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // field 6 (string)
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(::google::protobuf::internal::WireFormatLite::ReadBytes(
                input, pThis->mutable_field6()));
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

      // field 9 (UInt64)
      case 9: {
        if (tag == 72) {
         parse_field9:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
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
          DO_(sub_000000014118E940(input, pThis->mutable_field10()));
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
