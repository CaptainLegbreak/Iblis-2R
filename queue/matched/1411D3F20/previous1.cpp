// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class Message_1411D3470;
bool sub_00000001411D8770(::google::protobuf::io::CodedInputStream* input, Message_1411D3470* value);   // 0x00000001411D8770
bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60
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

// the message whose vtable at slot 0 has 0x00000001411D3D20 (its deleting destructor)
class Object_1411D3D20 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_1411D3470* mutable_field2();   // 0x00000001411CF7B0
    Message_1411D3470* mutable_field3();   // 0x00000001411CF870
    inline Message_1411AC9B0* add_field6() { return reinterpret_cast<Message_1411AC9B0*>(sub_0000000140C31730(&field6_)); }

    Object_1411D3D20();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000040u; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000080u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field1_;
    Message_1411D3470* field2_;
    Message_1411D3470* field3_;
    ::google::protobuf::uint32 field4_;
    ::google::protobuf::uint32 field5_;
    RepeatedPtrField_14015C740 field6_;
    ::google::protobuf::uint64 field7_;
    ::google::protobuf::uint64 field8_;
};

// 0x00000001411D3F20
bool Object_1411D3D20::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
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
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_1411D3470 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_00000001411D8770(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_1411D3470 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_00000001411D8770(input, mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // optional uint32 field4 = 4;
      case 4: {
        if (tag == 32) {
         parse_field4:
          DO_((sub_0000000140711F50(input, &field4_)));
          set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(45)) goto parse_field5;
        break;
      }

      // optional fixed32 field5 = 5;
      case 5: {
        if (tag == 45) {
         parse_field5:
          DO_((sub_0000000140753F60(input, &field5_)));
          set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // repeated Message_1411AC9B0 field6 = 6;
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_00000001411AC9B0(input, add_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // optional uint64 field7 = 7;
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field7_)));
          set_has_field7();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_field8;
        break;
      }

      // optional uint64 field8 = 8;
      case 8: {
        if (tag == 64) {
         parse_field8:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field8_)));
          set_has_field8();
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
