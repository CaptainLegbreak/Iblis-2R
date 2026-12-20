// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_1411A6BD0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001411ADED0(::google::protobuf::io::CodedInputStream* input, Message_1411A6BD0* value);   // 0x00000001411ADED0

void* sub_00000001411AE840(RepeatedPtrField_14015C740* pField);   // 0x00000001411AE840
// iblis: differs void and Message_1411A6BD0 are one message: Add() makes what the reader reads
class Message_1411AA2A0;
bool sub_00000001411AD820(::google::protobuf::io::CodedInputStream* input, Message_1411AA2A0* value);   // 0x00000001411AD820
Message_1411AA2A0* sub_00000001411AE770(RepeatedPtrField_14015C740* pField);   // 0x00000001411AE770

// the message whose vtable at slot 0 has 0x00000001411A7B30 (its deleting destructor)
class Object_1411A7B30 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_1411A6BD0* add_field1() { return reinterpret_cast<Message_1411A6BD0*>(sub_00000001411AE840(&field1_)); }
    inline Message_1411AA2A0* add_field2() { return sub_00000001411AE770(&field2_); }

    Object_1411A7B30();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_14015C740 field1_;
    RepeatedPtrField_14015C740 field2_;
};

// 0x00000001411A7CF0
bool Object_1411A7B30::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated Message_1411A6BD0 field1 = 1;
      case 1: {
        if (tag == 10) {
         parse_field1:
          DO_(sub_00000001411ADED0(input, add_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_field1;
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // repeated Message_1411AA2A0 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_00000001411AD820(input, add_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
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
