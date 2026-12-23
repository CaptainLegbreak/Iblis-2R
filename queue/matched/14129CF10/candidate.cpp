// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140735EB0(int tag_size, ::google::protobuf::uint32 tag, ::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000140735EB0
bool sub_0000000140736280(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* values);   // 0x0000000140736280
class Message_141198C10;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_0000000141199900(::google::protobuf::io::CodedInputStream* input, Message_141198C10* value);   // 0x0000000141199900
struct Message_140C31730;
Message_140C31730* sub_000000014111FB90(RepeatedPtrField_14015C740* pField);   // 0x000000014111FB90
class Message_14129EB30;
bool sub_000000014129EB30(::google::protobuf::io::CodedInputStream* input, Message_14129EB30* value);   // 0x000000014129EB30

// the message whose vtable at slot 0 has 0x000000014129CCC0 (its deleting destructor)
class Object_14129CCC0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline ::google::protobuf::RepeatedField< ::google::protobuf::uint32>* mutable_field2() { return &field2_; }
    inline Message_141198C10* add_field1() { return ((Message_141198C10*)sub_000000014111FB90(&field1_)); }
    Message_14129EB30* mutable_field4();   // 0x0000000141296E90

    Object_14129CCC0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    RepeatedPtrField_14015C740 field1_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32> field2_;
    mutable int _field2_cached_byte_size_;
    ::google::protobuf::uint64 field3_;
    Message_14129EB30* field4_;
};

// 0x000000014129CF10
bool Object_14129CCC0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // repeated Message_141198C10 field1 = 1;
      case 1: {
        if (tag == 10) {
         parse_field1:
          DO_(sub_0000000141199900(input, add_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(10)) goto parse_field1;
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // repeated uint32 field2 = 2 [packed = true];
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_((sub_0000000140736280(input, this->mutable_field2())));
        } else if (tag == 16) {
          DO_((sub_0000000140735EB0(1, 18, input, this->mutable_field2())));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional uint64 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field3_)));
          set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Message_14129EB30 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_000000014129EB30(input, mutable_field4()));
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
