// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_141109D90;
bool sub_0000000141109D90(::google::protobuf::io::CodedInputStream* input, Message_141109D90* value);   // 0x0000000141109D90
class Message_14122A810;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_140131720
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_000000014122A810(::google::protobuf::io::CodedInputStream* input, Message_14122A810* value);   // 0x000000014122A810
class Message_140BDCB30;
Message_140BDCB30* sub_000000014122ABF0(RepeatedPtrField_140131720* pField);   // 0x000000014122ABF0
// iblis: differs Message_140BDCB30 and Message_14122A810 are one message: Add() makes what the reader reads
bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250

// the message whose vtable at slot 0 has 0x000000014122A1A0 (its deleting destructor)
class Object_14122A1A0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_141109D90* GetChild();   // 0x0000000140BBA6D0
    inline Message_14122A810* add_field2() { return reinterpret_cast<Message_14122A810*>(sub_000000014122ABF0(&field2_)); }

    Object_14122A1A0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141109D90* field1_;
    RepeatedPtrField_140131720 field2_;
    ::google::protobuf::uint32 field3_;
};

// 0x0000000141229AD0
bool Object_14122A1A0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_141109D90 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_0000000141109D90(input, GetChild()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // repeated Message_14122A810 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_000000014122A810(input, add_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional uint32 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((sub_00000001406A2250(input, &field3_)));
          set_has_field3();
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
