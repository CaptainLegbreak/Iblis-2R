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
class Message_14119F8D0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_1411AE680
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001411AD700(::google::protobuf::io::CodedInputStream* input, Message_14119F8D0* value);   // 0x00000001411AD700
struct Message_1411AE680;
Message_1411AE680* sub_00000001411AE680(RepeatedPtrField_1411AE680* pField);   // 0x00000001411AE680

// the message whose vtable at slot 0 has 0x0000000141263FE0 (its deleting destructor)
class Object_141263FE0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Helper_0000000140C60AA0* mutable_field1();   // 0x0000000140C60AA0
    Message_1411AD4B0* mutable_field3();   // 0x00000001411036F0
    inline Message_14119F8D0* add_field4() { return ((Message_14119F8D0*)sub_00000001411AE680(&field4_)); }

    Object_141263FE0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Helper_0000000140C60AA0* field1_;
    Message_1411AD4B0* field3_;
    RepeatedPtrField_1411AE680 field4_;
};

// 0x0000000141264110
bool Object_141263FE0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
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
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // repeated Message_14119F8D0 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_00000001411AD700(input, add_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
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
