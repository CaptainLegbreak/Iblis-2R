// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_140748F50;
bool sub_00000001407130C0(::google::protobuf::io::CodedInputStream* input, Message_140748F50* value);   // 0x00000001407130C0
class Message_14073FB60;
bool sub_0000000140724C10(::google::protobuf::io::CodedInputStream* input, Message_14073FB60* value);   // 0x0000000140724C10
class Message_1407335A0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_0000000140737960(::google::protobuf::io::CodedInputStream* input, Message_1407335A0* value);   // 0x0000000140737960
class Msg_0000000140733420;
Msg_0000000140733420* sub_0000000140228CC0(RepeatedPtrField_14015C740* pField);   // 0x0000000140228CC0
// iblis: differs Msg_0000000140733420 and Message_1407335A0 are one message: Add() makes what the reader reads

// the message whose vtable at slot 0 has 0x0000000140736B10 (its deleting destructor)
class Object_140736B10 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_140748F50* mutable_field1();   // 0x0000000140718AE0
    Message_14073FB60* mutable_field2();   // 0x00000001407363E0
    inline Message_1407335A0* add_field3() { return reinterpret_cast<Message_1407335A0*>(sub_0000000140228CC0(&field3_)); }
    Message_1407335A0* mutable_field4();   // 0x0000000140140D30

    Object_140736B10();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_140748F50* field1_;
    Message_14073FB60* field2_;
    RepeatedPtrField_14015C740 field3_;
    Message_1407335A0* field4_;
};

// 0x0000000140736D60
bool Object_140736B10::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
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

      // optional Message_14073FB60 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_0000000140724C10(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // repeated Message_1407335A0 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_0000000140737960(input, add_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Message_1407335A0 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_0000000140737960(input, mutable_field4()));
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
