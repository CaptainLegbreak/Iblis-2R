// A protobuf 2.6 message's MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250
bool sub_000000014110B790(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x000000014110B790
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014110D980(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x000000014110D980
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_1410FB1D0
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    ::google::protobuf::string* field3_;   // 0x18
    ::google::protobuf::uint32 field4_;   // 0x20
    ::google::protobuf::uint32 field5_;   // 0x24
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field8_;   // 0x28
    bool field6_;   // 0x38
    bool field7_;   // 0x39
    bool field9_;   // 0x3A
    bool field10_;   // 0x3B

    inline void set_has_field3() { _has_bits_[0] |= 0x00000001u; }
    inline ::google::protobuf::string* mutable_field3() {
      set_has_field3();
      if (field3_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field3_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field3_;
    }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field9() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field10() { _has_bits_[0] |= 0x00000080u; }
};

// 0x00000001410FB1D0
bool sub_00000001410FB1D0(Message_1410FB1D0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 3 (string)
      case 3: {
        if (tag == 26) {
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

      // field 4 (UInt32)
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_((sub_00000001406A2250(input, &pThis->field4_)));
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
          DO_((sub_00000001406A2250(input, &pThis->field5_)));
          pThis->set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // field 6 (Bool)
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field6_))));
          pThis->set_has_field6();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // field 7 (Bool)
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field7_))));
          pThis->set_has_field7();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_field8;
        break;
      }

      // field 8 (prim)
      case 8: {
        if (tag == 64) {
         parse_field8:
          DO_((sub_000000014110B790(1, 64, input, &pThis->field8_)));
        } else if (tag == 66) {
          DO_((sub_000000014110D980(input, &pThis->field8_)));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_field8;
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
