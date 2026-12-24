// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class Message_1411AC9B0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_00000001411AC9B0(::google::protobuf::io::CodedInputStream* input, Message_1411AC9B0* value);   // 0x00000001411AC9B0
class Sub_1411ACEE0_3;
Sub_1411ACEE0_3* sub_0000000140C31730(RepeatedPtrField_14015C740* pField);   // 0x0000000140C31730
// iblis: differs Sub_1411ACEE0_3 and Message_1411AC9B0 are one message: Add() makes what the reader reads

// the message whose vtable at slot 0 has 0x00000001411DA440 (its deleting destructor)
class Object_1411DA440 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_1411AC9B0* add_field5() { return reinterpret_cast<Message_1411AC9B0*>(sub_0000000140C31730(&field5_)); }

    Object_1411DA440();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field1_;
    RepeatedPtrField_14015C740 field5_;
};

// 0x00000001411DA540
bool Object_1411DA440::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint64 field1 = 1;
      case 1: {
        if (tag == 8) {
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field1_)));
          set_has_field1();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // repeated Message_1411AC9B0 field5 = 5;
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_00000001411AC9B0(input, add_field5()));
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
