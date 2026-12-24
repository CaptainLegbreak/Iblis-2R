// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_1411C70E0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_1411C4D50
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001411C49E0(::google::protobuf::io::CodedInputStream* input, Message_1411C70E0* value);   // 0x00000001411C49E0
struct Message_1411C4D50;
Message_1411C4D50* sub_00000001411C4D50(RepeatedPtrField_1411C4D50* pField);   // 0x00000001411C4D50

// the message whose vtable at slot 0 has 0x00000001411C44F0 (its deleting destructor)
class Object_1411C44F0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_1411C70E0* add_field1() { return ((Message_1411C70E0*)sub_00000001411C4D50(&field1_)); }

    Object_1411C44F0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_1411C4D50 field1_;
};

// 0x00000001411C4680
bool Object_1411C44F0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated Message_1411C70E0 field1 = 1;
      case 1: {
        if (tag == 10) {
         parse_field1:
          DO_(sub_00000001411C49E0(input, add_field1()));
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
