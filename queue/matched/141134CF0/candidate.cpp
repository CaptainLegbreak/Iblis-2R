// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include <new>

#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format.h"


class Child_140BBA7F0;
class Msg_140BBA7F0;
Child_140BBA7F0* sub_0000000140BBA7F0(Msg_140BBA7F0* pThis);   // 0x0000000140BBA7F0

class CodedInput_1411A7D50;
class Message_14113DC10;
bool sub_000000014113DC10(CodedInput_1411A7D50* input, Message_14113DC10* value);   // 0x000000014113DC10

struct SubMessage_141130500;
struct Message_141130500;
SubMessage_141130500* sub_0000000141130500(Message_141130500* pThis);   // 0x0000000141130500

class CodedInput_1411A7D50;
class Message_141123E90;
bool sub_0000000141129930(CodedInput_1411A7D50* input, Message_141123E90* value);   // 0x0000000141129930


// the message whose vtable at slot 0 has 0x00000001411903C0 (its deleting destructor)
class Object_141134CF0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    inline const ::google::protobuf::string& field3() const { return *field3_; }
    inline ::google::protobuf::string* mutable_field3() {
      set_has_field3();
      if (field3_ == &::google::protobuf::internal::GetEmptyStringAlreadyInited()) {
        // Blizzard's build: a new string from the game's allocator, null if that fails
        void* pMemory = GetAllocator()->Allocate(sizeof(::google::protobuf::string), 16);
        field3_ = pMemory == NULL ? NULL : new (pMemory) ::google::protobuf::string;
      }
      return field3_;
    }

    Object_141134CF0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
    void* field2_;
    ::google::protobuf::string* field3_;
};

// 0x0000000141134CF0
bool Object_141134CF0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_14110A390 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014113DC10(reinterpret_cast<CodedInput_1411A7D50*>(input), reinterpret_cast<Message_14113DC10*>(sub_0000000140BBA7F0(reinterpret_cast<Msg_140BBA7F0*>(this)))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_14110A390 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_0000000141129930(reinterpret_cast<CodedInput_1411A7D50*>(input), reinterpret_cast<Message_141123E90*>(((void*)sub_0000000141130500((Message_141130500*)this)))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional string field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(::google::protobuf::internal::WireFormatLite::ReadString(
                input, this->mutable_field3()));
          DO_(::google::protobuf::internal::WireFormat::VerifyUTF8StringNamedField(
            this->field3(), ::google::protobuf::internal::WireFormat::PARSE, "field3"));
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
