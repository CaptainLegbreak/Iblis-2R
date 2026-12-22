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

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
bool sub_0000000141184660(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x0000000141184660
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141184660
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_0000000141184660(this, input);
    }
};
void* sub_000000014129F930(void* pMessage);   // 0x000000014129F930
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000141189EE0(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x0000000141189EE0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141189EE0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_0000000141189EE0(this, input);
    }
};
void* sub_000000014129F9F0(void* pMessage);   // 0x000000014129F9F0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60

struct Message_1412A2A80
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_141184660* field4_;   // 0x18
    ::google::protobuf::uint32 field3_;   // 0x20
    bool field5_;   // 0x24
    bool field6_;   // 0x25
    bool field7_;   // 0x26
    bool field11_;   // 0x27
    ::google::protobuf::uint64 field8_;   // 0x28
    Msg_141189EE0* field9_;   // 0x30
    ::google::protobuf::uint32 field10_;   // 0x38

    inline void set_has_field3() { _has_bits_[0] |= 0x00000001u; }
    inline Msg_141184660* mutable_field4() { return static_cast<Msg_141184660*>(sub_000000014129F930(this)); }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000020u; }
    inline Msg_141189EE0* mutable_field9() { return static_cast<Msg_141189EE0*>(sub_000000014129F9F0(this)); }
    inline void set_has_field10() { _has_bits_[0] |= 0x00000080u; }
    inline void set_has_field11() { _has_bits_[0] |= 0x00000100u; }
};

// 0x00000001412A2A80
bool sub_00000001412A2A80(Message_1412A2A80* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 3 (UInt32)
      case 3: {
        if (tag == 24) {
          DO_((sub_0000000140711F50(input, &pThis->field3_)));
          pThis->set_has_field3();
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
                input, pThis->mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // field 5 (Bool)
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field5_))));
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
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // field 9 (msg)
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field9()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(85)) goto parse_field10;
        break;
      }

      // field 10 (Fixed32)
      case 10: {
        if (tag == 85) {
         parse_field10:
          DO_((sub_0000000140753F60(input, &pThis->field10_)));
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
