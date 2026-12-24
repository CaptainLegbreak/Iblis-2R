// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_140748F50;
bool sub_00000001407130C0(::google::protobuf::io::CodedInputStream* input, Message_140748F50* value);   // 0x00000001407130C0
class Message_140D733F0;
bool sub_0000000140D733F0(::google::protobuf::io::CodedInputStream* input, Message_140D733F0* value);   // 0x0000000140D733F0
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
class Message_14075C6F0;
bool sub_00000001407248B0(::google::protobuf::io::CodedInputStream* input, Message_14075C6F0* value);   // 0x00000001407248B0
class Message_14075A1E0;
bool sub_00000001407249D0(::google::protobuf::io::CodedInputStream* input, Message_14075A1E0* value);   // 0x00000001407249D0
class Message_14073D9F0;
bool sub_0000000140724AF0(::google::protobuf::io::CodedInputStream* input, Message_14073D9F0* value);   // 0x0000000140724AF0
class Message_14073FB60;
bool sub_0000000140724C10(::google::protobuf::io::CodedInputStream* input, Message_14073FB60* value);   // 0x0000000140724C10

// the message whose vtable at slot 0 has 0x0000000140D72120 (its deleting destructor)
class Object_140D72120 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_140748F50* mutable_field1();   // 0x0000000140718AE0
    Message_140D733F0* mutable_field2();   // 0x0000000140D71070
    inline Message_140758630* add_field3() { return ((Message_140758630*)sub_0000000140725700(&field3_)); }
    Message_14075C6F0* mutable_field4();   // 0x0000000140721C60
    Message_14075A1E0* mutable_field5();   // 0x0000000140721D00
    Message_14073D9F0* mutable_field6();   // 0x0000000140721DA0
    Message_14073FB60* mutable_field7();   // 0x0000000140721E60

    Object_140D72120();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_140748F50* field1_;
    Message_140D733F0* field2_;
    RepeatedPtrField_140725700 field3_;
    Message_14075C6F0* field4_;
    Message_14075A1E0* field5_;
    Message_14073D9F0* field6_;
    Message_14073FB60* field7_;
};

// 0x0000000140D72490
bool Object_140D72120::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_140748F50 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001407130C0(input, mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_140D733F0 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_0000000140D733F0(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // repeated Message_140758630 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_0000000140724790(input, add_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Message_14075C6F0 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_00000001407248B0(input, mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // optional Message_14075A1E0 field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_00000001407249D0(input, mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // optional Message_14073D9F0 field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_0000000140724AF0(input, mutable_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // optional Message_14073FB60 field7 = 7;
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(sub_0000000140724C10(input, mutable_field7()));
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
