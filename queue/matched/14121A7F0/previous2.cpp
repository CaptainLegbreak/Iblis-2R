// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it, two optional
// message fields (the shape of the verified 0x14125B530).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Helper_0000000140C60AA0;
class Owner_0000000140C60AA0;
Helper_0000000140C60AA0* sub_0000000140C60AA0(Owner_0000000140C60AA0* pThis);   // 0x0000000140C60AA0

class CodedInput_14122C5C0;
class Helper_0000000140C60AA0;
struct Message_14118DE90;
bool sub_000000014118DE90(CodedInput_14122C5C0* input, Message_14118DE90* value);   // 0x000000014118DE90

class SubMessage_14120B5B0;
class Message_14120B5B0;
SubMessage_14120B5B0* sub_000000014120B5B0(Message_14120B5B0* pThis);   // 0x000000014120B5B0

class CodedInput_14122C5C0;
class Message_14121B270;
bool sub_000000014121B270(CodedInput_14122C5C0* input, Message_14121B270* value);   // 0x000000014121B270

class Object_14121A7F0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_14121A7F0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
    void* field2_;
};

// 0x000000014121A7F0
bool Object_14121A7F0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional message field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014118DE90(reinterpret_cast<CodedInput_14122C5C0*>(input), (Message_14118DE90*)(reinterpret_cast<Helper_0000000140C60AA0*>(sub_0000000140C60AA0(reinterpret_cast<Owner_0000000140C60AA0*>(this))))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional message field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_000000014121B270(reinterpret_cast<CodedInput_14122C5C0*>(input), reinterpret_cast<Message_14121B270*>(sub_000000014120B5B0(reinterpret_cast<Message_14120B5B0*>(this)))));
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
