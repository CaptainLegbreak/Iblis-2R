// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60
class Message_14118E5C0;
// protobuf's RepeatedPtrFieldBase: the elements, how many are in use, how many exist, the array's size
struct RepeatedPtrField_14015C740
{
    void** ppElements;   // 0x00
    int nSize;           // 0x08
    int nAllocated;      // 0x0C
    int nCapacity;       // 0x10
};
bool sub_000000014118E5C0(::google::protobuf::io::CodedInputStream* input, Message_14118E5C0* value);   // 0x000000014118E5C0
class Message_1411918C0;
Message_1411918C0* sub_00000001411918C0(RepeatedPtrField_14015C740* pField);   // 0x00000001411918C0
// iblis: differs Message_1411918C0 and Message_14118E5C0 are one message: Add() makes what the reader reads
class Message_141191970;
Message_141191970* sub_0000000141191970(RepeatedPtrField_14015C740* pField);   // 0x0000000141191970
// iblis: differs Message_141191970 and Message_14118E5C0 are one message: Add() makes what the reader reads

// the message whose vtable at slot 0 has 0x0000000141178780 (its deleting destructor)
class Object_141178780 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline Message_14118E5C0* add_field7() { return reinterpret_cast<Message_14118E5C0*>(sub_00000001411918C0(&field7_)); }
    inline Message_14118E5C0* add_field9() { return reinterpret_cast<Message_14118E5C0*>(sub_00000001411918C0(&field9_)); }
    inline Message_14118E5C0* add_field11() { return reinterpret_cast<Message_14118E5C0*>(sub_0000000141191970(&field11_)); }

    Object_141178780();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field12() { _has_bits_[0] |= 0x00000040u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field2_;
    ::google::protobuf::uint32 field3_;
    RepeatedPtrField_14015C740 field7_;
    RepeatedPtrField_14015C740 field9_;
    ::google::protobuf::uint32 field4_;
    ::google::protobuf::uint32 field12_;
    RepeatedPtrField_14015C740 field11_;
};

// 0x0000000141178960
bool Object_141178780::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional fixed32 field2 = 2;
      case 2: {
        if (tag == 21) {
          DO_((sub_0000000140753F60(input, &field2_)));
          set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(29)) goto parse_field3;
        break;
      }

      // optional fixed32 field3 = 3;
      case 3: {
        if (tag == 29) {
         parse_field3:
          DO_((sub_0000000140753F60(input, &field3_)));
          set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(37)) goto parse_field4;
        break;
      }

      // optional fixed32 field4 = 4;
      case 4: {
        if (tag == 37) {
         parse_field4:
          DO_((sub_0000000140753F60(input, &field4_)));
          set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // repeated Message_14118E5C0 field7 = 7;
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(sub_000000014118E5C0(input, add_field7()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // repeated Message_14118E5C0 field9 = 9;
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_(sub_000000014118E5C0(input, add_field9()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_field9;
        if (input->ExpectTag(90)) goto parse_field11;
        break;
      }

      // repeated Message_14118E5C0 field11 = 11;
      case 11: {
        if (tag == 90) {
         parse_field11:
          DO_(sub_000000014118E5C0(input, add_field11()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(90)) goto parse_field11;
        if (input->ExpectTag(101)) goto parse_field12;
        break;
      }

      // optional fixed32 field12 = 12;
      case 12: {
        if (tag == 101) {
         parse_field12:
          DO_((sub_0000000140753F60(input, &field12_)));
          set_has_field12();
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
