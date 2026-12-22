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

struct Object_14127E430
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014127E6A0
};
void* sub_000000014127B500(void* pMessage);   // 0x000000014127B500
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014127EFC0(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x000000014127EFC0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14127EFC0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_000000014127EFC0(this, input);
    }
};
void* sub_000000014127B5B0(void* pMessage);   // 0x000000014127B5B0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Object_14118CFD0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014118D0B0
};
void* sub_000000014127B640(void* pMessage);   // 0x000000014127B640
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_14127FF20
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Object_14127E430* field1_;   // 0x18
    ::google::protobuf::uint64 field2_;   // 0x20
    Msg_14127EFC0* field3_;   // 0x28
    Object_14118CFD0* field4_;   // 0x30

    inline Object_14127E430* mutable_field1() { return static_cast<Object_14127E430*>(sub_000000014127B500(this)); }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline Msg_14127EFC0* mutable_field3() { return static_cast<Msg_14127EFC0*>(sub_000000014127B5B0(this)); }
    inline Object_14118CFD0* mutable_field4() { return static_cast<Object_14118CFD0*>(sub_000000014127B640(this)); }
};

// 0x000000014127FF20
bool sub_000000014127FF20(Message_14127FF20* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field1()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(16)) goto parse_field2;
        break;
      }

      // field 2 (UInt64)
      case 2: {
        if (tag == 16) {
         parse_field2:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field2_))));
          pThis->set_has_field2();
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
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // field 4 (msg)
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field4()));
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
