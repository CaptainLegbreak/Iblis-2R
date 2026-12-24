// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Helper_0000000140BE5690;
struct CodedInput_1411A7D50;
struct Message_141109970;
bool sub_0000000141109970(CodedInput_1411A7D50* input, Message_141109970* value);   // 0x0000000141109970
class Message_141128DF0;
bool sub_0000000141128DF0(::google::protobuf::io::CodedInputStream* input, Message_141128DF0* value);   // 0x0000000141128DF0
bool sub_00000001409F26E0(::google::protobuf::io::CodedInputStream* input, double* value);   // 0x00000001409F26E0

// the message whose vtable at slot 0 has 0x00000001411689A0 (its deleting destructor)
class Object_1411689A0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Helper_0000000140BE5690* mutable_field1();   // 0x0000000140BE5690
    Message_141128DF0* mutable_field2();   // 0x000000014107F330

    Object_1411689A0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Helper_0000000140BE5690* field1_;
    Message_141128DF0* field2_;
    double field3_;
};

// 0x00000001411681D0
bool Object_1411689A0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Helper_0000000140BE5690 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_0000000141109970((CodedInput_1411A7D50*)input, (Message_141109970*)(mutable_field1())));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_141128DF0 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_0000000141128DF0(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(25)) goto parse_field3;
        break;
      }

      // optional double field3 = 3;
      case 3: {
        if (tag == 25) {
         parse_field3:
          DO_((sub_00000001409F26E0(input, &field3_)));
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
