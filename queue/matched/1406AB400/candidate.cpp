// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_1406ACD30;
bool sub_00000001406ACD30(::google::protobuf::io::CodedInputStream* input, Message_1406ACD30* value);   // 0x00000001406ACD30
class Message_1406D9250;
bool sub_00000001406A33C0(::google::protobuf::io::CodedInputStream* input, Message_1406D9250* value);   // 0x00000001406A33C0
class Message_1406E0300;
bool sub_00000001406A7100(::google::protobuf::io::CodedInputStream* input, Message_1406E0300* value);   // 0x00000001406A7100
class Message_1406E6870;
bool sub_00000001406A7220(::google::protobuf::io::CodedInputStream* input, Message_1406E6870* value);   // 0x00000001406A7220
class Message_1406A7340;
bool sub_00000001406A7340(::google::protobuf::io::CodedInputStream* input, Message_1406A7340* value);   // 0x00000001406A7340
class Message_1406E5740;
bool sub_00000001406A7530(::google::protobuf::io::CodedInputStream* input, Message_1406E5740* value);   // 0x00000001406A7530
class Message_1406DA740;
bool sub_00000001406A7650(::google::protobuf::io::CodedInputStream* input, Message_1406DA740* value);   // 0x00000001406A7650
class Message_1406E1540;
bool sub_00000001406A7770(::google::protobuf::io::CodedInputStream* input, Message_1406E1540* value);   // 0x00000001406A7770
class Message_1406E7910;
bool sub_00000001406A7890(::google::protobuf::io::CodedInputStream* input, Message_1406E7910* value);   // 0x00000001406A7890
class Message_1406A79B0;
bool sub_00000001406A79B0(::google::protobuf::io::CodedInputStream* input, Message_1406A79B0* value);   // 0x00000001406A79B0
class Message_1406DDA00;
bool sub_00000001406A7C10(::google::protobuf::io::CodedInputStream* input, Message_1406DDA00* value);   // 0x00000001406A7C10
class Message_1406E37C0;
bool sub_00000001406A7D30(::google::protobuf::io::CodedInputStream* input, Message_1406E37C0* value);   // 0x00000001406A7D30
class Message_1406E2780;
bool sub_00000001406A7E50(::google::protobuf::io::CodedInputStream* input, Message_1406E2780* value);   // 0x00000001406A7E50
bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250

// the message whose vtable at slot 0 has 0x00000001406AAFB0 (its deleting destructor)
class Object_1406AAFB0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_1406ACD30* mutable_field1();   // 0x00000001406A9EE0
    Message_1406D9250* mutable_field2();   // 0x00000001406A3780
    Message_1406E0300* mutable_field3();   // 0x00000001406A3840
    Message_1406E6870* mutable_field4();   // 0x00000001406A38F0
    Message_1406A7340* mutable_field5();   // 0x00000001406A39B0
    Message_1406E5740* mutable_field6();   // 0x00000001406A3A40
    Message_1406DA740* mutable_field7();   // 0x00000001406A3AD0
    Message_1406E1540* mutable_field8();   // 0x00000001406A3B40
    Message_1406E7910* mutable_field9();   // 0x00000001406A3BE0
    Message_1406A79B0* mutable_field10();   // 0x00000001406A3C70
    Message_1406DDA00* MutableChild();   // 0x00000001406A3D20
    Message_1406E37C0* mutable_field12();   // 0x00000001406A3DE0
    Message_1406E2780* mutable_field13();   // 0x00000001406A3EB0

    Object_1406AAFB0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field14() { _has_bits_[0] |= 0x00002000u; }
    inline void set_has_field15() { _has_bits_[0] |= 0x00004000u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1406ACD30* field1_;
    Message_1406D9250* field2_;
    Message_1406E0300* field3_;
    Message_1406E6870* field4_;
    Message_1406A7340* field5_;
    Message_1406E5740* field6_;
    Message_1406DA740* field7_;
    Message_1406E1540* field8_;
    Message_1406E7910* field9_;
    Message_1406A79B0* field10_;
    Message_1406DDA00* field11_;
    Message_1406E37C0* field12_;
    Message_1406E2780* field13_;
    ::google::protobuf::uint32 field14_;
    ::google::protobuf::uint32 field15_;
};

// 0x00000001406AB400
bool Object_1406AAFB0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_1406ACD30 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001406ACD30(input, mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_1406D9250 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_00000001406A33C0(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_1406E0300 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_00000001406A7100(input, mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Message_1406E6870 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_00000001406A7220(input, mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // optional Message_1406A7340 field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_00000001406A7340(input, mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional Message_1406E5740 field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_00000001406A7530(input, mutable_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // optional Message_1406DA740 field7 = 7;
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(sub_00000001406A7650(input, mutable_field7()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // optional Message_1406E1540 field8 = 8;
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(sub_00000001406A7770(input, mutable_field8()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // optional Message_1406E7910 field9 = 9;
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_(sub_00000001406A7890(input, mutable_field9()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // optional Message_1406A79B0 field10 = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(sub_00000001406A79B0(input, mutable_field10()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // optional Message_1406DDA00 field11 = 11;
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_(sub_00000001406A7C10(input, MutableChild()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(98)) goto parse_field12;
        break;
      }

      // optional Message_1406E37C0 field12 = 12;
      case 12: {
        if (tag == 98) {
         parse_field12:
          DO_(sub_00000001406A7D30(input, mutable_field12()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(106)) goto parse_field13;
        break;
      }

      // optional Message_1406E2780 field13 = 13;
      case 13: {
        if (tag == 106) {
         parse_field13:
          DO_(sub_00000001406A7E50(input, mutable_field13()));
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
          DO_((sub_00000001406A2250(input, &field14_)));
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
          DO_((sub_00000001406A2250(input, &field15_)));
          set_has_field15();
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
