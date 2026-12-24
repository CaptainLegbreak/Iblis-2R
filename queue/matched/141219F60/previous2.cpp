// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class Message_141190A30;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_141191D20
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_0000000141190A30(::google::protobuf::io::CodedInputStream* input, Message_141190A30* value);   // 0x0000000141190A30
struct Message_141191D20;
Message_141191D20* sub_0000000141191D20(RepeatedPtrField_141191D20* pField);   // 0x0000000141191D20
class Message_141178960;
bool sub_000000014118EC70(::google::protobuf::io::CodedInputStream* input, Message_141178960* value);   // 0x000000014118EC70

// the message whose vtable at slot 0 has 0x0000000141219DB0 (its deleting destructor)
class Object_141219DB0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_141190A30* add_field1() { return ((Message_141190A30*)sub_0000000141191D20(&field1_)); }
    Message_141178960* mutable_field3();   // 0x000000014120B500

    Object_141219DB0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_141191D20 field1_;
    ::google::protobuf::uint64 field2_;
    Message_141178960* field3_;
};

// 0x0000000141219F60
bool Object_141219DB0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated Message_141190A30 field1 = 1;
      case 1: {
        if (tag == 10) {
         parse_field1:
          DO_(sub_0000000141190A30(input, add_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_field1;
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // optional uint64 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field2_)));
          set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_141178960 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_000000014118EC70(input, mutable_field3()));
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
