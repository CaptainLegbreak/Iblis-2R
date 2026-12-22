// Ported by tools/clone_port.py from the verified 0x0000000140D65A00 (Object_1411FCFA0::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_00000001411FCFA0 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Message_140748F50;
class CodedInput_14122C5C0;
class Helper_0000000140C60AA0;
bool sub_000000014118DE90(CodedInput_14122C5C0* input, Helper_0000000140C60AA0* value);   // 0x000000014118DE90
class Message_14075B8D0;
class CodedInput_14122C5C0;
class Helper_0000000140C60AA0;
bool sub_000000014118DE90(CodedInput_14122C5C0* input, Helper_0000000140C60AA0* value);   // 0x000000014118DE90
class Message_14073FB60;
class CodedInput_14122C5C0;
class Message_1411AA2A0;
bool sub_00000001411AD820(CodedInput_14122C5C0* input, Message_1411AA2A0* value);   // 0x00000001411AD820

class Helper_0000000140C60AA0;
class Owner_0000000140C60AA0;
Helper_0000000140C60AA0* sub_0000000140C60AA0(Owner_0000000140C60AA0* pThis);   // 0x0000000140C60AA0

class Helper_0000000140C35770;
class Owner_0000000140C35770;
Helper_0000000140C35770* sub_0000000140C35770(Owner_0000000140C35770* pThis);   // 0x0000000140C35770

class SubMessage_1411F8BB0;
class Message_1411F8BB0;
SubMessage_1411F8BB0* sub_00000001411F8BB0(Message_1411F8BB0* pThis);   // 0x00000001411F8BB0

// the message whose vtable at slot 0 has 0x0000000140D65820 (its deleting destructor)
class Object_1411FCFA0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_1411FCFA0();

    bool sub_00000001411FCFA0(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
    void* field2_;
    void* field3_;
};

// 0x00000001411FCFA0
bool Object_1411FCFA0::sub_00000001411FCFA0(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_140748F50 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014118DE90(reinterpret_cast<CodedInput_14122C5C0*>(input), reinterpret_cast<Helper_0000000140C60AA0*>(sub_0000000140C60AA0(reinterpret_cast<Owner_0000000140C60AA0*>(this)))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_14075B8D0 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_000000014118DE90(reinterpret_cast<CodedInput_14122C5C0*>(input), reinterpret_cast<Helper_0000000140C60AA0*>(sub_0000000140C35770(reinterpret_cast<Owner_0000000140C35770*>(this)))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_14073FB60 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_00000001411AD820(reinterpret_cast<CodedInput_14122C5C0*>(input), reinterpret_cast<Message_1411AA2A0*>(sub_00000001411F8BB0(reinterpret_cast<Message_1411F8BB0*>(this)))));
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
