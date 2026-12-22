// A protobuf 2.6 message's MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted from the tags, readers
// and accessors the original uses).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/message.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/generated_message_util.h"
#include "google/protobuf/repeated_field.h"
// the varint and limit functions of coded_stream.cc are inlined at every sub-message here
#define inline __forceinline
#include "google/protobuf/io/coded_stream_ltcg.h"
#undef inline
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"
#include <assert.h>

struct Msg_1407130C0;
bool sub_00000001407130C0(::google::protobuf::io::CodedInputStream* input, Msg_1407130C0* value);   // 0x00000001407130C0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140718AE0(void* pMessage);   // 0x0000000140718AE0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Object_14072FA90
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014072FBE0
};
void* sub_000000014072F080(void* pMessage);   // 0x000000014072F080
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_140724790;
bool sub_0000000140724790(::google::protobuf::io::CodedInputStream* input, Msg_140724790* value);   // 0x0000000140724790
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140725700(void* pField);   // 0x0000000140725700
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1407248B0;
bool sub_00000001407248B0(::google::protobuf::io::CodedInputStream* input, Msg_1407248B0* value);   // 0x00000001407248B0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140721C60(void* pMessage);   // 0x0000000140721C60
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1407249D0;
bool sub_00000001407249D0(::google::protobuf::io::CodedInputStream* input, Msg_1407249D0* value);   // 0x00000001407249D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140721D00(void* pMessage);   // 0x0000000140721D00
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_140724AF0;
bool sub_0000000140724AF0(::google::protobuf::io::CodedInputStream* input, Msg_140724AF0* value);   // 0x0000000140724AF0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140721DA0(void* pMessage);   // 0x0000000140721DA0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_140724C10;
bool sub_0000000140724C10(::google::protobuf::io::CodedInputStream* input, Msg_140724C10* value);   // 0x0000000140724C10
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000140721E60(void* pMessage);   // 0x0000000140721E60
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014075F160(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x000000014075F160
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14075F160
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_000000014075F160(this, input);
    }
};
void* sub_000000014072F110(void* pMessage);   // 0x000000014072F110
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_1407305B0
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_1407130C0* field1_;   // 0x18
    Object_14072FA90* field2_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Msg_140724790> field3_;   // 0x28
    Msg_1407248B0* field4_;   // 0x40
    Msg_1407249D0* field5_;   // 0x48
    Msg_140724AF0* field6_;   // 0x50
    Msg_140724C10* field7_;   // 0x58
    Msg_14075F160* field8_;   // 0x60

    inline Msg_1407130C0* mutable_field1() { return static_cast<Msg_1407130C0*>(sub_0000000140718AE0(this)); }
    inline Object_14072FA90* mutable_field2() { return static_cast<Object_14072FA90*>(sub_000000014072F080(this)); }
    inline Msg_140724790* add_field3() { return static_cast<Msg_140724790*>(sub_0000000140725700(&field3_)); }
    inline Msg_1407248B0* mutable_field4() { return static_cast<Msg_1407248B0*>(sub_0000000140721C60(this)); }
    inline Msg_1407249D0* mutable_field5() { return static_cast<Msg_1407249D0*>(sub_0000000140721D00(this)); }
    inline Msg_140724AF0* mutable_field6() { return static_cast<Msg_140724AF0*>(sub_0000000140721DA0(this)); }
    inline Msg_140724C10* mutable_field7() { return static_cast<Msg_140724C10*>(sub_0000000140721E60(this)); }
    inline Msg_14075F160* mutable_field8() { return static_cast<Msg_14075F160*>(sub_000000014072F110(this)); }
};

// 0x00000001407305B0
bool sub_00000001407305B0(Message_1407305B0* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_00000001407130C0(input, pThis->mutable_field1()));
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
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // field 3 (msg)
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_0000000140724790(input, pThis->add_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // field 4 (msg)
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_00000001407248B0(input, pThis->mutable_field4()));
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
          DO_(sub_00000001407249D0(input, pThis->mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // field 6 (msg)
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_0000000140724AF0(input, pThis->mutable_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // field 7 (msg)
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(sub_0000000140724C10(input, pThis->mutable_field7()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(66)) goto parse_field8;
        break;
      }

      // field 8 (msg)
      case 8: {
        if (tag == 66) {
         parse_field8:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field8()));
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
