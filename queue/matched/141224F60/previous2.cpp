// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_141225430;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_141225640
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_0000000141225430(::google::protobuf::io::CodedInputStream* input, Message_141225430* value);   // 0x0000000141225430
struct Message_141225640;
Message_141225640* sub_0000000141225640(RepeatedPtrField_141225640* pField);   // 0x0000000141225640

// the message whose vtable at slot 0 has 0x0000000141224E70 (its deleting destructor)
class Object_141224E70 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_141225430* add_field1() { return ((Message_141225430*)sub_0000000141225640(&field1_)); }

    Object_141224E70();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_141225640 field1_;
};

// 0x0000000141224F60
bool Object_141224E70::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated Message_141225430 field1 = 1;
      case 1: {
        if (tag == 10) {
         parse_field1:
          DO_(sub_0000000141225430(input, add_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_field1;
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
