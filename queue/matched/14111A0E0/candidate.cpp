// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Helper_0000000140BE5690;
struct CodedInput_1411A7D50;
struct Message_141109970;
bool sub_0000000141109970(CodedInput_1411A7D50* input, Message_141109970* value);   // 0x0000000141109970
class Message_1411282F0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_140131720
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001411282F0(::google::protobuf::io::CodedInputStream* input, Message_1411282F0* value);   // 0x00000001411282F0
class Sub_141128820_3;
Sub_141128820_3* sub_0000000140BB67C0(RepeatedPtrField_140131720* pField);   // 0x0000000140BB67C0
// iblis: differs Sub_141128820_3 and Message_1411282F0 are one message: Add() makes what the reader reads

// the message whose vtable at slot 0 has 0x0000000141119F40 (its deleting destructor)
class Object_141119F40 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Helper_0000000140BE5690* mutable_field1();   // 0x0000000140BE5690
    inline Message_1411282F0* add_field2() { return reinterpret_cast<Message_1411282F0*>(sub_0000000140BB67C0(&field2_)); }

    Object_141119F40();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Helper_0000000140BE5690* field1_;
    RepeatedPtrField_140131720 field2_;
};

// 0x000000014111A0E0
bool Object_141119F40::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Helper_0000000140BE5690 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_0000000141109970((CodedInput_1411A7D50*)input, (Message_141109970*)(mutable_field1())));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // repeated Message_1411282F0 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_00000001411282F0(input, add_field2()));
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
