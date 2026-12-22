// A protobuf 2.6 message's MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

enum Enum4_141274340 {
  Enum4_141274340_0 = 0,
  Enum4_141274340_1 = 1
};
inline bool Enum4_141274340_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
      return true;
    default:
      return false;
  }
}
struct Msg_1411AC5C0;
bool sub_00000001411AC5C0(::google::protobuf::io::CodedInputStream* input, Msg_1411AC5C0* value);   // 0x00000001411AC5C0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141199C50(void* pMessage);   // 0x0000000141199C50
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000141276C80(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x0000000141276C80
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141276C80
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_0000000141276C80(this, input);
    }
};
void* sub_0000000141271BE0(void* pMessage);   // 0x0000000141271BE0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1412797D0;
bool sub_00000001412797D0(::google::protobuf::io::CodedInputStream* input, Msg_1412797D0* value);   // 0x00000001412797D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001411291E0(void* pMessage);   // 0x00000001411291E0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141274340
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_1411AC5C0* field1_;   // 0x18
    Msg_141276C80* field2_;   // 0x20
    char aUnknown028[0x2C - 0x28];
    Enum4_141274340 field4_;   // 0x2C
    Msg_1412797D0* field5_;   // 0x30

    inline Msg_1411AC5C0* mutable_field1() { return static_cast<Msg_1411AC5C0*>(sub_0000000141199C50(this)); }
    inline Msg_141276C80* mutable_field2() { return static_cast<Msg_141276C80*>(sub_0000000141271BE0(this)); }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline void set_field4(Enum4_141274340 value) { assert(Enum4_141274340_IsValid(value)); set_has_field4(); field4_ = value; }
    inline Msg_1412797D0* mutable_field5() { return static_cast<Msg_1412797D0*>(sub_00000001411291E0(this)); }
};

// 0x0000000141274340
bool sub_0000000141274340(Message_141274340* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (msg)
      case 1: {
        if (tag == 10) {
          DO_(sub_00000001411AC5C0(input, pThis->mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(18)) goto parse_field2;
        break;
      }

      // field 2 (msg)
      case 2: {
        if (tag == 18) {
         parse_field2:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(32)) goto parse_field4;
        break;
      }

      // field 4 (enum)
      case 4: {
        if (tag == 32) {
         parse_field4:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Enum4_141274340_IsValid(value)) {
            pThis->set_field4(static_cast< Enum4_141274340 >(value));
          } else {
            pThis->_unknown_fields_.AddVarint(4, value);
          }
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        break;
      }

      // field 5 (msg)
      case 5: {
        if (tag == 42) {
         parse_field5:
          DO_(sub_00000001412797D0(input, pThis->mutable_field5()));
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
              input, tag, &pThis->_unknown_fields_));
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
