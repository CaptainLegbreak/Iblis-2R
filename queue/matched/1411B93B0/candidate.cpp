// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include <new>

#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/wire_format.h"


class Child_140C35800;
class Msg_140C35800;
Child_140C35800* sub_0000000140C35800(Msg_140C35800* pThis);   // 0x0000000140C35800

class CodedInput_14122C5C0;
class Message_1411C22D0;
bool sub_00000001411C22D0(CodedInput_14122C5C0* input, Message_1411C22D0* value);   // 0x00000001411C22D0

struct SubMessage_1411B4BC0;
struct Message_1411B4BC0;
SubMessage_1411B4BC0* sub_00000001411B4BC0(Message_1411B4BC0* pThis);   // 0x00000001411B4BC0

class CodedInput_14122C5C0;
class Message_1411A8550;
bool sub_00000001411ADFF0(CodedInput_14122C5C0* input, Message_1411A8550* value);   // 0x00000001411ADFF0


// the message whose vtable at slot 0 has 0x0000000141214C00 (its deleting destructor)
class Object_1411B93B0 : public ::google::protobuf::Message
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

    Object_1411B93B0();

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

// 0x00000001411B93B0
bool Object_1411B93B0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_14118E940 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001411C22D0(reinterpret_cast<CodedInput_14122C5C0*>(input), reinterpret_cast<Message_1411C22D0*>(sub_0000000140C35800(reinterpret_cast<Msg_140C35800*>(this)))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_14118E940 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_00000001411ADFF0(reinterpret_cast<CodedInput_14122C5C0*>(input), reinterpret_cast<Message_1411A8550*>(((void*)sub_00000001411B4BC0((Message_1411B4BC0*)this)))));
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
