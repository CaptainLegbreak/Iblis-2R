// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
bool sub_000000014071FC60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::int32* value);   // 0x000000014071FC60

class Object_14074D530 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_14074D530();
    virtual ~Object_14074D530() {}

    Object_14074D530* New() const;   // 0x000000014074D5A0
    void Clear();   // 0x000000014074D640
    bool IsInitialized() const;   // 0x00000001400A8580
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);
    int ByteSize() const;   // 0x000000014074EA10
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x000000014074E160
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x000000014074E620
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x000000014074F160
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x000000014074F6C0

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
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
    inline void set_has_field27() { _has_bits_[0] |= 0x04000000u; }
    inline void set_has_field28() { _has_bits_[0] |= 0x08000000u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field1_;
    ::google::protobuf::uint32 field2_;
    ::google::protobuf::uint32 field3_;
    ::google::protobuf::uint32 field4_;
    ::google::protobuf::uint32 field5_;
    ::google::protobuf::int32 field8_;
    ::google::protobuf::int32 field9_;
    ::google::protobuf::int32 field10_;
    ::google::protobuf::uint32 field12_;
    bool field6_;
    bool field7_;
    bool field11_;
    bool field24_;
    ::google::protobuf::uint32 field13_;
    ::google::protobuf::uint32 field14_;
    ::google::protobuf::uint32 field15_;
    ::google::protobuf::uint32 field16_;
    ::google::protobuf::uint32 field17_;
    ::google::protobuf::uint32 field18_;
    ::google::protobuf::uint32 field19_;
    ::google::protobuf::uint32 field20_;
    ::google::protobuf::uint32 field21_;
    ::google::protobuf::uint32 field22_;
    ::google::protobuf::int32 field23_;
    ::google::protobuf::uint32 field25_;
    ::google::protobuf::uint32 field26_;
    ::google::protobuf::uint32 field27_;
    ::google::protobuf::uint32 field28_;
};

// 0x000000014074D700
bool Object_14074D530::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 field1 = 1;
      case 1: {
        if (tag == 8) {
          DO_((sub_0000000140711F50(input, &field1_)));
          set_has_field1();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // optional uint32 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_((sub_0000000140711F50(input, &field2_)));
          set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional uint32 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((sub_0000000140711F50(input, &field3_)));
          set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // optional uint32 field4 = 4;
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_((sub_0000000140711F50(input, &field4_)));
          set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional uint32 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((sub_0000000140711F50(input, &field5_)));
          set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional bool field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field6_)));
          set_has_field6();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // optional bool field7 = 7;
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field7_)));
          set_has_field7();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_field8;
        break;
      }

      // optional int32 field8 = 8;
      case 8: {
        if (tag == 64) {
         parse_field8:
          DO_((sub_000000014071FC60(input, &field8_)));
          set_has_field8();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(72)) goto parse_field9;
        break;
      }

      // optional int32 field9 = 9;
      case 9: {
        if (tag == 72) {
         parse_field9:
          DO_((sub_000000014071FC60(input, &field9_)));
          set_has_field9();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(80)) goto parse_field10;
        break;
      }

      // optional int32 field10 = 10;
      case 10: {
        if (tag == 80) {
         parse_field10:
          DO_((sub_000000014071FC60(input, &field10_)));
          set_has_field10();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(88)) goto parse_field11;
        break;
      }

      // optional bool field11 = 11;
      case 11: {
        if (tag == 88) {
         parse_field11:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field11_)));
          set_has_field11();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(96)) goto parse_field12;
        break;
      }

      // optional uint32 field12 = 12;
      case 12: {
        if (tag == 96) {
         parse_field12:
          DO_((sub_0000000140711F50(input, &field12_)));
          set_has_field12();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(104)) goto parse_field13;
        break;
      }

      // optional uint32 field13 = 13;
      case 13: {
        if (tag == 104) {
         parse_field13:
          DO_((sub_0000000140711F50(input, &field13_)));
          set_has_field13();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(112)) goto parse_field14;
        break;
      }

      // optional uint32 field14 = 14;
      case 14: {
        if (tag == 112) {
         parse_field14:
          DO_((sub_0000000140711F50(input, &field14_)));
          set_has_field14();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(120)) goto parse_field15;
        break;
      }

      // optional uint32 field15 = 15;
      case 15: {
        if (tag == 120) {
         parse_field15:
          DO_((sub_0000000140711F50(input, &field15_)));
          set_has_field15();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(128)) goto parse_field16;
        break;
      }

      // optional uint32 field16 = 16;
      case 16: {
        if (tag == 128) {
         parse_field16:
          DO_((sub_0000000140711F50(input, &field16_)));
          set_has_field16();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(136)) goto parse_field17;
        break;
      }

      // optional uint32 field17 = 17;
      case 17: {
        if (tag == 136) {
         parse_field17:
          DO_((sub_0000000140711F50(input, &field17_)));
          set_has_field17();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(144)) goto parse_field18;
        break;
      }

      // optional uint32 field18 = 18;
      case 18: {
        if (tag == 144) {
         parse_field18:
          DO_((sub_0000000140711F50(input, &field18_)));
          set_has_field18();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(152)) goto parse_field19;
        break;
      }

      // optional uint32 field19 = 19;
      case 19: {
        if (tag == 152) {
         parse_field19:
          DO_((sub_0000000140711F50(input, &field19_)));
          set_has_field19();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(160)) goto parse_field20;
        break;
      }

      // optional uint32 field20 = 20;
      case 20: {
        if (tag == 160) {
         parse_field20:
          DO_((sub_0000000140711F50(input, &field20_)));
          set_has_field20();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(168)) goto parse_field21;
        break;
      }

      // optional uint32 field21 = 21;
      case 21: {
        if (tag == 168) {
         parse_field21:
          DO_((sub_0000000140711F50(input, &field21_)));
          set_has_field21();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(176)) goto parse_field22;
        break;
      }

      // optional uint32 field22 = 22;
      case 22: {
        if (tag == 176) {
         parse_field22:
          DO_((sub_0000000140711F50(input, &field22_)));
          set_has_field22();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(184)) goto parse_field23;
        break;
      }

      // optional int32 field23 = 23;
      case 23: {
        if (tag == 184) {
         parse_field23:
          DO_((sub_000000014071FC60(input, &field23_)));
          set_has_field23();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(192)) goto parse_field24;
        break;
      }

      // optional bool field24 = 24;
      case 24: {
        if (tag == 192) {
         parse_field24:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field24_)));
          set_has_field24();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(200)) goto parse_field25;
        break;
      }

      // optional uint32 field25 = 25;
      case 25: {
        if (tag == 200) {
         parse_field25:
          DO_((sub_0000000140711F50(input, &field25_)));
          set_has_field25();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(208)) goto parse_field26;
        break;
      }

      // optional uint32 field26 = 26;
      case 26: {
        if (tag == 208) {
         parse_field26:
          DO_((sub_0000000140711F50(input, &field26_)));
          set_has_field26();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(216)) goto parse_field27;
        break;
      }

      // optional uint32 field27 = 27;
      case 27: {
        if (tag == 216) {
         parse_field27:
          DO_((sub_0000000140711F50(input, &field27_)));
          set_has_field27();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(224)) goto parse_field28;
        break;
      }

      // optional uint32 field28 = 28;
      case 28: {
        if (tag == 224) {
         parse_field28:
          DO_((sub_0000000140711F50(input, &field28_)));
          set_has_field28();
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
              input, tag, mutable_unknown_fields()));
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
