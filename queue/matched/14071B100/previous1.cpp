// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_14071CA30;
bool sub_000000014071CA30(::google::protobuf::io::CodedInputStream* input, Message_14071CA30* value);   // 0x000000014071CA30
class Message_140748F50;
bool sub_00000001407130C0(::google::protobuf::io::CodedInputStream* input, Message_140748F50* value);   // 0x00000001407130C0
class Message_140750000;
bool sub_0000000140716E00(::google::protobuf::io::CodedInputStream* input, Message_140750000* value);   // 0x0000000140716E00
class Message_140756570;
bool sub_0000000140716F20(::google::protobuf::io::CodedInputStream* input, Message_140756570* value);   // 0x0000000140716F20
class Message_140717040;
bool sub_0000000140717040(::google::protobuf::io::CodedInputStream* input, Message_140717040* value);   // 0x0000000140717040
class Message_140755440;
bool sub_0000000140717230(::google::protobuf::io::CodedInputStream* input, Message_140755440* value);   // 0x0000000140717230
class Message_14074A440;
bool sub_0000000140717350(::google::protobuf::io::CodedInputStream* input, Message_14074A440* value);   // 0x0000000140717350
class Message_140751240;
bool sub_0000000140717470(::google::protobuf::io::CodedInputStream* input, Message_140751240* value);   // 0x0000000140717470
class Message_140757610;
bool sub_0000000140717590(::google::protobuf::io::CodedInputStream* input, Message_140757610* value);   // 0x0000000140717590
class Message_1407176B0;
bool sub_00000001407176B0(::google::protobuf::io::CodedInputStream* input, Message_1407176B0* value);   // 0x00000001407176B0
class Message_14074D700;
bool sub_0000000140717910(::google::protobuf::io::CodedInputStream* input, Message_14074D700* value);   // 0x0000000140717910
class Message_1407534C0;
bool sub_0000000140717A30(::google::protobuf::io::CodedInputStream* input, Message_1407534C0* value);   // 0x0000000140717A30
class Message_140752480;
bool sub_0000000140717B50(::google::protobuf::io::CodedInputStream* input, Message_140752480* value);   // 0x0000000140717B50
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50

// the message whose vtable at slot 0 has 0x000000014071ACB0 (its deleting destructor)
class Object_14071ACB0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_14071CA30* mutable_field1();   // 0x0000000140719BE0
    Message_140748F50* mutable_field2();   // 0x0000000140713480
    Message_140750000* mutable_field3();   // 0x0000000140713540
    Message_140756570* mutable_field4();   // 0x00000001407135F0
    Message_140717040* mutable_field5();   // 0x00000001407136B0
    Message_140755440* mutable_field6();   // 0x0000000140713740
    Message_14074A440* mutable_field7();   // 0x00000001407137D0
    Message_140751240* mutable_field8();   // 0x0000000140713840
    Message_140757610* mutable_field9();   // 0x00000001407138E0
    Message_1407176B0* mutable_field10();   // 0x0000000140713970
    Message_14074D700* mutable_field11();   // 0x0000000140713A20
    Message_1407534C0* mutable_field12();   // 0x0000000140713AE0
    Message_140752480* mutable_field13();   // 0x0000000140713BB0

    Object_14071ACB0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field14() { _has_bits_[0] |= 0x00002000u; }
    inline void set_has_field15() { _has_bits_[0] |= 0x00004000u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14071CA30* field1_;
    Message_140748F50* field2_;
    Message_140750000* field3_;
    Message_140756570* field4_;
    Message_140717040* field5_;
    Message_140755440* field6_;
    Message_14074A440* field7_;
    Message_140751240* field8_;
    Message_140757610* field9_;
    Message_1407176B0* field10_;
    Message_14074D700* field11_;
    Message_1407534C0* field12_;
    Message_140752480* field13_;
    ::google::protobuf::uint32 field14_;
    ::google::protobuf::uint32 field15_;
};

// 0x000000014071B100
bool Object_14071ACB0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_14071CA30 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014071CA30(input, mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_140748F50 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_00000001407130C0(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_140750000 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_0000000140716E00(input, mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Message_140756570 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_0000000140716F20(input, mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // optional Message_140717040 field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_0000000140717040(input, mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional Message_140755440 field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_0000000140717230(input, mutable_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // optional Message_14074A440 field7 = 7;
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(sub_0000000140717350(input, mutable_field7()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // optional Message_140751240 field8 = 8;
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(sub_0000000140717470(input, mutable_field8()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // optional Message_140757610 field9 = 9;
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_(sub_0000000140717590(input, mutable_field9()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // optional Message_1407176B0 field10 = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(sub_00000001407176B0(input, mutable_field10()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // optional Message_14074D700 field11 = 11;
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_(sub_0000000140717910(input, mutable_field11()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(98)) goto parse_field12;
        break;
      }

      // optional Message_1407534C0 field12 = 12;
      case 12: {
        if (tag == 98) {
         parse_field12:
          DO_(sub_0000000140717A30(input, mutable_field12()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(106)) goto parse_field13;
        break;
      }

      // optional Message_140752480 field13 = 13;
      case 13: {
        if (tag == 106) {
         parse_field13:
          DO_(sub_0000000140717B50(input, mutable_field13()));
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
