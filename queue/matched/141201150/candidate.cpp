// Ported by tools/clone_port.py from the verified 0x000000014121E750 (Object_141201150::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_0000000141201150 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class Message_14118E2B0;
class CodedInput_14122C5C0;
class Message_14118E2B0;
bool sub_000000014118E2B0(CodedInput_14122C5C0* input, Message_14118E2B0* value);   // 0x000000014118E2B0

class Child_140C356E0;
class Owner_140C356E0
{
public:
    Child_140C356E0* GetChild();   // 0x0000000140C356E0
};

// the message whose vtable at slot 0 has 0x000000014121E5A0 (its deleting destructor)
class Sub_00000001411200A0;
class Msg_00000001411200A0;
Sub_00000001411200A0* sub_00000001411200A0(Msg_00000001411200A0* pThis);   // 0x00000001411200A0

class Object_141201150 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_141201150();

    bool sub_0000000141201150(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
    void* field2_;
    ::google::protobuf::uint64 field3_;
};

// 0x0000000141201150
bool Object_141201150::sub_0000000141201150(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_14118E2B0 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_000000014118E2B0(reinterpret_cast<CodedInput_14122C5C0*>(input), reinterpret_cast<Message_14118E2B0*>(reinterpret_cast<Owner_140C356E0*>(this)->GetChild())));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // optional Message_14118E2B0 field2 = 2;
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(sub_000000014118E2B0(reinterpret_cast<CodedInput_14122C5C0*>(input), reinterpret_cast<Message_14118E2B0*>(sub_00000001411200A0(reinterpret_cast<Msg_00000001411200A0*>(this)))));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional uint64 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field3_)));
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
