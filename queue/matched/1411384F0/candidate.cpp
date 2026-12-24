// Ported by tools/clone_port.py from the verified 0x000000014118D2D0 (Object_1411384F0::MergePartialFromCodedStream): the same code once relocations are masked.
// A protobuf 2.6 generated message: sub_00000001411384F0 as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

class CodedInput_1411A7D50;
class Helper_0000000140BE5690;
struct Message_141109970;
bool sub_0000000141109970(CodedInput_1411A7D50* input, Message_141109970* value);   // 0x0000000141109970

class Helper_0000000140BE5690;
class Owner_0000000140BE5690;
Helper_0000000140BE5690* sub_0000000140BE5690(Owner_0000000140BE5690* pThis);   // 0x0000000140BE5690

// the message whose vtable at slot 0 has 0x000000014118D1D0 (its deleting destructor)
class Object_1411384F0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_1411384F0();

    bool sub_00000001411384F0(::google::protobuf::io::CodedInputStream* input);

private:

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    void* field1_;
};

// 0x00000001411384F0
bool Object_1411384F0::sub_00000001411384F0(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_141109970 field1 = 1;
      case 1: {
        if (tag == 10) {
          DO_(sub_0000000141109970(reinterpret_cast<CodedInput_1411A7D50*>(input), (Message_141109970*)(reinterpret_cast<Helper_0000000140BE5690*>(sub_0000000140BE5690(reinterpret_cast<Owner_0000000140BE5690*>(this))))));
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
