// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include <new>

#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format.h"

class Message_1406D9250;
bool sub_00000001406A33C0(::google::protobuf::io::CodedInputStream* input, Message_1406D9250* value);   // 0x00000001406A33C0
class Message_1406CDCF0;
bool sub_00000001406B4DF0(::google::protobuf::io::CodedInputStream* input, Message_1406CDCF0* value);   // 0x00000001406B4DF0
class Message_1406CFE60;
bool sub_00000001406B4F10(::google::protobuf::io::CodedInputStream* input, Message_1406CFE60* value);   // 0x00000001406B4F10
class Message_1406EA4E0;
bool sub_00000001406B4CD0(::google::protobuf::io::CodedInputStream* input, Message_1406EA4E0* value);   // 0x00000001406B4CD0
class Message_1406E8930;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_1406B5A00
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001406B4A90(::google::protobuf::io::CodedInputStream* input, Message_1406E8930* value);   // 0x00000001406B4A90
struct Message_1406B5A00;
Message_1406B5A00* sub_00000001406B5A00(RepeatedPtrField_1406B5A00* pField);   // 0x00000001406B5A00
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
class Message_1406DDA00;
bool sub_00000001406A7C10(::google::protobuf::io::CodedInputStream* input, Message_1406DDA00* value);   // 0x00000001406A7C10
class Message_1406E2780;
bool sub_00000001406A7E50(::google::protobuf::io::CodedInputStream* input, Message_1406E2780* value);   // 0x00000001406A7E50

// the message whose vtable at slot 0 has 0x0000000140CF1D20 (its deleting destructor)
class Object_140CF1D20 : public ::google::protobuf::Message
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
    Message_1406D9250* mutable_field3();   // 0x00000001406D7370
    Message_1406CDCF0* mutable_field4();   // 0x00000001406D7430
    Message_1406CFE60* mutable_field5();   // 0x0000000140C06D70
    Message_1406EA4E0* mutable_field6();   // 0x0000000140C06DE0
    inline Message_1406E8930* add_field7() { return ((Message_1406E8930*)sub_00000001406B5A00(&field7_)); }
    Message_1406E0300* mutable_field8();   // 0x0000000140C06E80
    Message_1406E6870* MutableChild();   // 0x0000000140C06F40
    Message_1406A7340* mutable_field10();   // 0x0000000140C07000
    Message_1406E5740* mutable_field11();   // 0x0000000140C07090
    Message_1406DA740* mutable_field12();   // 0x0000000140C07120
    Message_1406E1540* mutable_field13();   // 0x0000000140C071A0
    Message_1406E7910* mutable_field14();   // 0x0000000140C07240
    Message_1406DDA00* mutable_field15();   // 0x0000000140C072E0
    Message_1406E2780* mutable_field16();   // 0x0000000140C073B0

    Object_140CF1D20();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field1_;
    ::google::protobuf::string* field2_;
    Message_1406D9250* field3_;
    Message_1406CDCF0* field4_;
    Message_1406CFE60* field5_;
    Message_1406EA4E0* field6_;
    RepeatedPtrField_1406B5A00 field7_;
    Message_1406E0300* field8_;
    Message_1406E6870* field9_;
    Message_1406A7340* field10_;
    Message_1406E5740* field11_;
    Message_1406DA740* field12_;
    Message_1406E1540* field13_;
    Message_1406E7910* field14_;
    Message_1406DDA00* field15_;
    Message_1406E2780* field16_;
};

// 0x0000000140CF2240
bool Object_140CF1D20::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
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

      // optional Message_1406D9250 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_00000001406A33C0(input, mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Message_1406CDCF0 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_00000001406B4DF0(input, mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // optional Message_1406CFE60 field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_00000001406B4F10(input, mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional Message_1406EA4E0 field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_00000001406B4CD0(input, mutable_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // repeated Message_1406E8930 field7 = 7;
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(sub_00000001406B4A90(input, add_field7()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // optional Message_1406E0300 field8 = 8;
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(sub_00000001406A7100(input, mutable_field8()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // optional Message_1406E6870 field9 = 9;
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_(sub_00000001406A7220(input, MutableChild()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(82)) goto parse_field10;
        break;
      }

      // optional Message_1406A7340 field10 = 10;
      case 10: {
        if (tag == 82) {
         parse_field10:
          DO_(sub_00000001406A7340(input, mutable_field10()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // optional Message_1406E5740 field11 = 11;
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_(sub_00000001406A7530(input, mutable_field11()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(98)) goto parse_field12;
        break;
      }

      // optional Message_1406DA740 field12 = 12;
      case 12: {
        if (tag == 98) {
         parse_field12:
          DO_(sub_00000001406A7650(input, mutable_field12()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(106)) goto parse_field13;
        break;
      }

      // optional Message_1406E1540 field13 = 13;
      case 13: {
        if (tag == 106) {
         parse_field13:
          DO_(sub_00000001406A7770(input, mutable_field13()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(114)) goto parse_field14;
        break;
      }

      // optional Message_1406E7910 field14 = 14;
      case 14: {
        if (tag == 114) {
         parse_field14:
          DO_(sub_00000001406A7890(input, mutable_field14()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(122)) goto parse_field15;
        break;
      }

      // optional Message_1406DDA00 field15 = 15;
      case 15: {
        if (tag == 122) {
         parse_field15:
          DO_(sub_00000001406A7C10(input, mutable_field15()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(130)) goto parse_field16;
        break;
      }

      // optional Message_1406E2780 field16 = 16;
      case 16: {
        if (tag == 130) {
         parse_field16:
          DO_(sub_00000001406A7E50(input, mutable_field16()));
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
