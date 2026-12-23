// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class Helper_0000000140C60AA0;
struct CodedInput_14122C5C0;
struct Message_14118DE90;
bool sub_000000014118DE90(CodedInput_14122C5C0* input, Message_14118DE90* value);   // 0x000000014118DE90
class Message_1411AD4B0;
bool sub_00000001411AD4B0(::google::protobuf::io::CodedInputStream* input, Message_1411AD4B0* value);   // 0x00000001411AD4B0

enum Object_1411F46C0_Field6 {
  Object_1411F46C0_Field6_0 = 0,
  Object_1411F46C0_Field6_1 = 1
};

inline bool Object_1411F46C0_Field6_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x00000001411F46C0 (its deleting destructor)
class Object_1411F46C0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Helper_0000000140C60AA0* mutable_field1();   // 0x0000000140C60AA0
    Helper_0000000140C60AA0* mutable_field2();   // 0x0000000140C35770
    Message_1411AD4B0* mutable_field3();   // 0x00000001411DC540
    Helper_0000000140C60AA0* mutable_field4();   // 0x00000001411DC6A0
    inline void set_field6(Object_1411F46C0_Field6 value) {
      assert(Object_1411F46C0_Field6_IsValid(value));
      set_has_field6();
      field6_ = value;
    }

    Object_1411F46C0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field5() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000020u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Helper_0000000140C60AA0* field1_;
    Helper_0000000140C60AA0* field2_;
    Message_1411AD4B0* field3_;
    Helper_0000000140C60AA0* field4_;
    ::google::protobuf::uint64 field5_;
    Object_1411F46C0_Field6 field6_;
};

// 0x00000001411F4830
bool Object_1411F46C0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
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
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Helper_0000000140C60AA0 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_000000014118DE90((CodedInput_14122C5C0*)input, (Message_14118DE90*)(mutable_field2())));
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

      // optional Helper_0000000140C60AA0 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_000000014118DE90((CodedInput_14122C5C0*)input, (Message_14118DE90*)(mutable_field4())));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional uint64 field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field5_)));
          set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional enum Object_1411F46C0_Field6 field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Object_1411F46C0_Field6_IsValid(value)) {
            set_field6(static_cast< Object_1411F46C0_Field6 >(value));
          } else {
            mutable_unknown_fields()->AddVarint(6, value);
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
