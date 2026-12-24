// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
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

enum Object_1412BAD50_Field2 {
  Object_1412BAD50_Field2_1 = 1,
  Object_1412BAD50_Field2_3 = 3,
  Object_1412BAD50_Field2_4 = 4
};

inline bool Object_1412BAD50_Field2_IsValid(int value) {
  switch(value) {
    case 1:
    case 3:
    case 4:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x00000001412BAD50 (its deleting destructor)
class Object_1412BAD50 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_1411AC9B0* add_field1() { return reinterpret_cast<Message_1411AC9B0*>(sub_0000000140C31730(&field1_)); }
    inline void set_field2(Object_1412BAD50_Field2 value) {
      assert(Object_1412BAD50_Field2_IsValid(value));
      set_has_field2();
      field2_ = value;
    }

    Object_1412BAD50();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_14015C740 field1_;
    Object_1412BAD50_Field2 field2_;
};

// 0x00000001412BAED0
bool Object_1412BAD50::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated Message_1411AC9B0 field1 = 1;
      case 1: {
        if (tag == 10) {
         parse_field1:
          DO_(sub_00000001411AC9B0(input, add_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_field1;
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // optional enum Object_1412BAD50_Field2 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Object_1412BAD50_Field2_IsValid(value)) {
            set_field2(static_cast< Object_1412BAD50_Field2 >(value));
          } else {
            mutable_unknown_fields()->AddVarint(2, value);
          }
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
