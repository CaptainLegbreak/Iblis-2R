// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Helper_0000000140C60AA0;
struct CodedInput_14122C5C0;
struct Message_14118DE90;
bool sub_000000014118DE90(CodedInput_14122C5C0* input, Message_14118DE90* value);   // 0x000000014118DE90
class Message_1411AD4B0;
bool sub_00000001411AD4B0(::google::protobuf::io::CodedInputStream* input, Message_1411AD4B0* value);   // 0x00000001411AD4B0
class Message_1411F7A60;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001411F7A60(::google::protobuf::io::CodedInputStream* input, Message_1411F7A60* value);   // 0x00000001411F7A60
class Message_140C57F30;
Message_140C57F30* sub_0000000141266880(RepeatedPtrField_14015C740* pField);   // 0x0000000141266880
// iblis: differs Message_140C57F30 and Message_1411F7A60 are one message: Add() makes what the reader reads

// the message whose vtable at slot 0 has 0x0000000141265400 (its deleting destructor)
class Object_141265400 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Helper_0000000140C60AA0* mutable_field1();   // 0x0000000140C60AA0
    Message_1411AD4B0* mutable_field3();   // 0x00000001411036F0
    inline Message_1411F7A60* add_field5() { return reinterpret_cast<Message_1411F7A60*>(sub_0000000141266880(&field5_)); }

    Object_141265400();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Helper_0000000140C60AA0* field1_;
    Message_1411AD4B0* field3_;
    RepeatedPtrField_14015C740 field5_;
};

// 0x0000000141265600
bool Object_141265400::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Helper_0000000140C60AA0 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014118DE90((CodedInput_14122C5C0*)input, (Message_14118DE90*)(mutable_field1())));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_1411AD4B0 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_00000001411AD4B0(input, mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // repeated Message_1411F7A60 field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_00000001411F7A60(input, add_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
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
