// Ported by tools/clone_port.py from the verified 0x0000000140D73DC0 (Object_14123EA40::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_000000014123EA40 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class Message_140748F50;
class CodedInput_14122C5C0;
class Message_141243AC0;
bool sub_0000000141243AC0(CodedInput_14122C5C0* input, Message_141243AC0* value);   // 0x0000000141243AC0

void* sub_000000014123AE10(void* pThis);   // 0x000000014123AE10

// the message whose vtable at slot 0 has 0x0000000140D73C30 (its deleting destructor)
class Object_14123EA40 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_14123EA40();

    bool sub_000000014123EA40(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
    ::google::protobuf::uint64 field2_;
};

// 0x000000014123EA40
bool Object_14123EA40::sub_000000014123EA40(::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_0000000141243AC0(reinterpret_cast<CodedInput_14122C5C0*>(input), reinterpret_cast<Message_141243AC0*>(sub_000000014123AE10(this))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // optional uint64 field2 = 2;
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field2_)));
          set_has_field2();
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
