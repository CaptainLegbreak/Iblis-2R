// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include <new>

#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format.h"

class Message_140748F50;
bool sub_00000001407130C0(::google::protobuf::io::CodedInputStream* input, Message_140748F50* value);   // 0x00000001407130C0
class Message_14073D9F0;
bool sub_0000000140724AF0(::google::protobuf::io::CodedInputStream* input, Message_14073D9F0* value);   // 0x0000000140724AF0
class Message_14073FB60;
bool sub_0000000140724C10(::google::protobuf::io::CodedInputStream* input, Message_14073FB60* value);   // 0x0000000140724C10
class Message_14075A1E0;
bool sub_00000001407249D0(::google::protobuf::io::CodedInputStream* input, Message_14075A1E0* value);   // 0x00000001407249D0
class Message_140758630;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_140725700
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_0000000140724790(::google::protobuf::io::CodedInputStream* input, Message_140758630* value);   // 0x0000000140724790
struct Message_140725700;
Message_140725700* sub_0000000140725700(RepeatedPtrField_140725700* pField);   // 0x0000000140725700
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
class Message_14074D700;
bool sub_0000000140717910(::google::protobuf::io::CodedInputStream* input, Message_14074D700* value);   // 0x0000000140717910
class Message_140752480;
bool sub_0000000140717B50(::google::protobuf::io::CodedInputStream* input, Message_140752480* value);   // 0x0000000140717B50

// the message whose vtable at slot 0 has 0x0000000140D75FF0 (its deleting destructor)
class Object_140D75FF0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline const ::google::protobuf::string& field1() const { return *field1_; }
    inline ::google::protobuf::string* mutable_field1() {
      set_has_field1();
      if (field1_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field1_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field1_;
    }
    inline const ::google::protobuf::string& field2() const { return *field2_; }
    inline ::google::protobuf::string* mutable_field2() {
      set_has_field2();
      if (field2_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field2_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field2_;
    }
    Message_140748F50* mutable_field3();   // 0x0000000140747070
    Message_14073D9F0* mutable_field4();   // 0x0000000140747130
    Message_14073FB60* mutable_field5();   // 0x0000000140C826A0
    Message_14075A1E0* mutable_field6();   // 0x0000000140C82710
    inline Message_140758630* add_field7() { return ((Message_140758630*)sub_0000000140725700(&field7_)); }
    Message_140750000* mutable_field8();   // 0x0000000140C827B0
    Message_140756570* MutableChild();   // 0x0000000140C82870
    Message_140717040* mutable_field10();   // 0x0000000140C82930
    Message_140755440* mutable_field11();   // 0x0000000140C829C0
    Message_14074A440* mutable_field12();   // 0x0000000140C82A50
    Message_140751240* mutable_field13();   // 0x0000000140C82AD0
    Message_140757610* mutable_field14();   // 0x0000000140C82B70
    Message_14074D700* mutable_field15();   // 0x0000000140C82C10
    Message_140752480* mutable_field16();   // 0x0000000140C82CE0

    Object_140D75FF0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;
    ::google::protobuf::string* field2_;
    Message_140748F50* field3_;
    Message_14073D9F0* field4_;
    Message_14073FB60* field5_;
    Message_14075A1E0* field6_;
    RepeatedPtrField_140725700 field7_;
    Message_140750000* field8_;
    Message_140756570* field9_;
    Message_140717040* field10_;
    Message_140755440* field11_;
    Message_14074A440* field12_;
    Message_140751240* field13_;
    Message_140757610* field14_;
    Message_14074D700* field15_;
    Message_140752480* field16_;
};

// 0x0000000140D76510
bool Object_140D75FF0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(16383);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional string field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field1()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field1(), ::google::protobuf::internal::WireFormat::PARSE, "field1"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional string field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field2()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field2(), ::google::protobuf::internal::WireFormat::PARSE, "field2"));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_140748F50 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_00000001407130C0(input, mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Message_14073D9F0 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_0000000140724AF0(input, mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // optional Message_14073FB60 field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_0000000140724C10(input, mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional Message_14075A1E0 field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_00000001407249D0(input, mutable_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // repeated Message_140758630 field7 = 7;
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(sub_0000000140724790(input, add_field7()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // optional Message_140750000 field8 = 8;
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(sub_0000000140716E00(input, mutable_field8()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // optional Message_140756570 field9 = 9;
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_(sub_0000000140716F20(input, MutableChild()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // optional Message_140717040 field10 = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(sub_0000000140717040(input, mutable_field10()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // optional Message_140755440 field11 = 11;
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_(sub_0000000140717230(input, mutable_field11()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(98)) goto parse_field12;
        break;
      }

      // optional Message_14074A440 field12 = 12;
      case 12: {
        if (tag == 98) {
         parse_field12:
          DO_(sub_0000000140717350(input, mutable_field12()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(106)) goto parse_field13;
        break;
      }

      // optional Message_140751240 field13 = 13;
      case 13: {
        if (tag == 106) {
         parse_field13:
          DO_(sub_0000000140717470(input, mutable_field13()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(114)) goto parse_field14;
        break;
      }

      // optional Message_140757610 field14 = 14;
      case 14: {
        if (tag == 114) {
         parse_field14:
          DO_(sub_0000000140717590(input, mutable_field14()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(122)) goto parse_field15;
        break;
      }

      // optional Message_14074D700 field15 = 15;
      case 15: {
        if (tag == 122) {
         parse_field15:
          DO_(sub_0000000140717910(input, mutable_field15()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(130)) goto parse_field16;
        break;
      }

      // optional Message_140752480 field16 = 16;
      case 16: {
        if (tag == 130) {
         parse_field16:
          DO_(sub_0000000140717B50(input, mutable_field16()));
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
