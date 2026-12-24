// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it, two optional
// message fields (the shape of the verified 0x1411D6B90).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class Helper_0000000140BE5690;
class Owner_0000000140BE5690;
Helper_0000000140BE5690* sub_0000000140BE5690(Owner_0000000140BE5690* pThis);   // 0x0000000140BE5690

class CodedInput_1411A7D50;
class Helper_0000000140BE5690;
struct Message_141109970;
bool sub_0000000141109970(CodedInput_1411A7D50* input, Message_141109970* value);   // 0x0000000141109970

class Value_14107F330;
class Owner_14107F330;
Value_14107F330* sub_000000014107F330(Owner_14107F330* pThis);   // 0x000000014107F330

class CodedInput_1411A7D50;
class Message_141128DF0;
bool sub_0000000141128DF0(CodedInput_1411A7D50* input, Message_141128DF0* value);   // 0x0000000141128DF0

class Object_14115D2A0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_14115D2A0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
    void* field2_;
};

// 0x000000014115D2A0
bool Object_14115D2A0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_0000000141109970(reinterpret_cast<CodedInput_1411A7D50*>(input), (Message_141109970*)(reinterpret_cast<Helper_0000000140BE5690*>(sub_0000000140BE5690(reinterpret_cast<Owner_0000000140BE5690*>(this))))));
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
          DO_(sub_0000000141128DF0(reinterpret_cast<CodedInput_1411A7D50*>(input), reinterpret_cast<Message_141128DF0*>(sub_000000014107F330(reinterpret_cast<Owner_14107F330*>(this)))));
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
