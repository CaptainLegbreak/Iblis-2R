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

struct Message_140C82D80
{
    void* MutableChild();   // 0x0000000140C82D80
    // iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
};
struct Msg_140724C10;
bool sub_0000000140724C10(::google::protobuf::io::CodedInputStream* input, Msg_140724C10* value);   // 0x0000000140724C10
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014072B3E0(void* pMessage);   // 0x000000014072B3E0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_140716E00;
bool sub_0000000140716E00(::google::protobuf::io::CodedInputStream* input, Msg_140716E00* value);   // 0x0000000140716E00
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014072B450(void* pMessage);   // 0x000000014072B450
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_140716F20;
bool sub_0000000140716F20(::google::protobuf::io::CodedInputStream* input, Msg_140716F20* value);   // 0x0000000140716F20
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014072B500(void* pMessage);   // 0x000000014072B500
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_140717040;
bool sub_0000000140717040(::google::protobuf::io::CodedInputStream* input, Msg_140717040* value);   // 0x0000000140717040
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014072B5C0(void* pMessage);   // 0x000000014072B5C0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_140717910;
bool sub_0000000140717910(::google::protobuf::io::CodedInputStream* input, Msg_140717910* value);   // 0x0000000140717910
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
static __forceinline bool ReadFloat(::google::protobuf::io::CodedInputStream* input, float* value)
{
    ::google::protobuf::uint32 temp;
    if (!sub_0000000140753F60(input, &temp)) return false;
    *value = ::google::protobuf::internal::WireFormatLite::DecodeFloat(temp);
    return true;
}
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

struct Message_140D7B660
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_140724C10* field1_;   // 0x18
    Msg_140716E00* field2_;   // 0x20
    Msg_140716F20* field3_;   // 0x28
    Msg_140717040* field4_;   // 0x30
    Msg_140717910* field5_;   // 0x38
    bool field6_;   // 0x40
    bool field7_;   // 0x41
    bool field8_;   // 0x42
    float field10_;   // 0x44
    ::google::protobuf::uint64 field9_;   // 0x48
    float field11_;   // 0x50
    float field12_;   // 0x54
    float field13_;   // 0x58
    float field14_;   // 0x5C
    float field15_;   // 0x60
    float field16_;   // 0x64
    float field17_;   // 0x68
    float field18_;   // 0x6C
    ::google::protobuf::uint64 field19_;   // 0x70
    ::google::protobuf::uint64 field20_;   // 0x78
    ::google::protobuf::uint64 field21_;   // 0x80
    ::google::protobuf::uint64 field22_;   // 0x88
    ::google::protobuf::uint64 field23_;   // 0x90
    ::google::protobuf::uint32 field24_;   // 0x98
    ::google::protobuf::uint32 field25_;   // 0x9C
    float field26_;   // 0xA0

    inline Msg_140724C10* mutable_field1() { return static_cast<Msg_140724C10*>(sub_000000014072B3E0(this)); }
    inline Msg_140716E00* mutable_field2() { return static_cast<Msg_140716E00*>(sub_000000014072B450(this)); }
    inline Msg_140716F20* mutable_field3() { return static_cast<Msg_140716F20*>(sub_000000014072B500(this)); }
    inline Msg_140717040* mutable_field4() { return static_cast<Msg_140717040*>(sub_000000014072B5C0(this)); }
    inline Msg_140717910* mutable_field5() { return static_cast<Msg_140717910*>(reinterpret_cast<Message_140C82D80*>(this)->MutableChild()); }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000080u; }
    inline void set_has_field9() { _has_bits_[0] |= 0x00000100u; }
    inline void set_has_field10() { _has_bits_[0] |= 0x00000200u; }
    inline void set_has_field11() { _has_bits_[0] |= 0x00000400u; }
    inline void set_has_field12() { _has_bits_[0] |= 0x00000800u; }
    inline void set_has_field13() { _has_bits_[0] |= 0x00001000u; }
    inline void set_has_field14() { _has_bits_[0] |= 0x00002000u; }
    inline void set_has_field15() { _has_bits_[0] |= 0x00004000u; }
    inline void set_has_field16() { _has_bits_[0] |= 0x00008000u; }
    inline void set_has_field17() { _has_bits_[0] |= 0x00010000u; }
    inline void set_has_field18() { _has_bits_[0] |= 0x00020000u; }
    inline void set_has_field19() { _has_bits_[0] |= 0x00040000u; }
    inline void set_has_field20() { _has_bits_[0] |= 0x00080000u; }
    inline void set_has_field21() { _has_bits_[0] |= 0x00100000u; }
    inline void set_has_field22() { _has_bits_[0] |= 0x00200000u; }
    inline void set_has_field23() { _has_bits_[0] |= 0x00400000u; }
    inline void set_has_field24() { _has_bits_[0] |= 0x00800000u; }
    inline void set_has_field25() { _has_bits_[0] |= 0x01000000u; }
    inline void set_has_field26() { _has_bits_[0] |= 0x02000000u; }
};

// 0x0000000140D7B660
bool sub_0000000140D7B660(Message_140D7B660* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_0000000140724C10(input, pThis->mutable_field1()));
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
          DO_(sub_0000000140716E00(input, pThis->mutable_field2()));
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
          DO_(sub_0000000140716F20(input, pThis->mutable_field3()));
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
          DO_(sub_0000000140717040(input, pThis->mutable_field4()));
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
          DO_(sub_0000000140717910(input, pThis->mutable_field5()));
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

      // field 8 (Bool)
      case 8: {
        if (tag == 64) {
         parse_field8:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &pThis->field8_))));
          pThis->set_has_field8();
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
        if (input->ExpectTag(85)) goto parse_field10;
        break;
      }

      // field 10 (Float)
      case 10: {
        if (tag == 85) {
         parse_field10:
          DO_((ReadFloat(input, &pThis->field10_)));
          pThis->set_has_field10();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(93)) goto parse_field11;
        break;
      }

      // field 11 (Float)
      case 11: {
        if (tag == 93) {
         parse_field11:
          DO_((ReadFloat(input, &pThis->field11_)));
          pThis->set_has_field11();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(101)) goto parse_field12;
        break;
      }

      // field 12 (Float)
      case 12: {
        if (tag == 101) {
         parse_field12:
          DO_((ReadFloat(input, &pThis->field12_)));
          pThis->set_has_field12();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(109)) goto parse_field13;
        break;
      }

      // field 13 (Float)
      case 13: {
        if (tag == 109) {
         parse_field13:
          DO_((ReadFloat(input, &pThis->field13_)));
          pThis->set_has_field13();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(117)) goto parse_field14;
        break;
      }

      // field 14 (Float)
      case 14: {
        if (tag == 117) {
         parse_field14:
          DO_((ReadFloat(input, &pThis->field14_)));
          pThis->set_has_field14();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(125)) goto parse_field15;
        break;
      }

      // field 15 (Float)
      case 15: {
        if (tag == 125) {
         parse_field15:
          DO_((ReadFloat(input, &pThis->field15_)));
          pThis->set_has_field15();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(133)) goto parse_field16;
        break;
      }

      // field 16 (Float)
      case 16: {
        if (tag == 133) {
         parse_field16:
          DO_((ReadFloat(input, &pThis->field16_)));
          pThis->set_has_field16();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(141)) goto parse_field17;
        break;
      }

      // field 17 (Float)
      case 17: {
        if (tag == 141) {
         parse_field17:
          DO_((ReadFloat(input, &pThis->field17_)));
          pThis->set_has_field17();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(149)) goto parse_field18;
        break;
      }

      // field 18 (Float)
      case 18: {
        if (tag == 149) {
         parse_field18:
          DO_((ReadFloat(input, &pThis->field18_)));
          pThis->set_has_field18();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(152)) goto parse_field19;
        break;
      }

      // field 19 (UInt64)
      case 19: {
        if (tag == 152) {
         parse_field19:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field19_))));
          pThis->set_has_field19();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(160)) goto parse_field20;
        break;
      }

      // field 20 (UInt64)
      case 20: {
        if (tag == 160) {
         parse_field20:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field20_))));
          pThis->set_has_field20();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(168)) goto parse_field21;
        break;
      }

      // field 21 (UInt64)
      case 21: {
        if (tag == 168) {
         parse_field21:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field21_))));
          pThis->set_has_field21();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(176)) goto parse_field22;
        break;
      }

      // field 22 (UInt64)
      case 22: {
        if (tag == 176) {
         parse_field22:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field22_))));
          pThis->set_has_field22();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(184)) goto parse_field23;
        break;
      }

      // field 23 (UInt64)
      case 23: {
        if (tag == 184) {
         parse_field23:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field23_))));
          pThis->set_has_field23();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(192)) goto parse_field24;
        break;
      }

      // field 24 (UInt32)
      case 24: {
        if (tag == 192) {
         parse_field24:
          DO_((sub_0000000140711F50(input, &pThis->field24_)));
          pThis->set_has_field24();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(200)) goto parse_field25;
        break;
      }

      // field 25 (UInt32)
      case 25: {
        if (tag == 200) {
         parse_field25:
          DO_((sub_0000000140711F50(input, &pThis->field25_)));
          pThis->set_has_field25();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(213)) goto parse_field26;
        break;
      }

      // field 26 (Float)
      case 26: {
        if (tag == 213) {
         parse_field26:
          DO_((ReadFloat(input, &pThis->field26_)));
          pThis->set_has_field26();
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
