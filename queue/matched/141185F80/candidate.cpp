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

bool sub_000000014117CC00(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x000000014117CC00
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14117CC00
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_000000014117CC00(this, input);
    }
};
void* sub_000000014117C650(void* pMessage);   // 0x000000014117C650
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Object_14117EBA0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014117ED10
};
void* sub_0000000141170B30(void* pMessage);   // 0x0000000141170B30
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_000000014117F6F0(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x000000014117F6F0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14117F6F0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_000000014117F6F0(this, input);
    }
};
void* sub_0000000141170BC0(void* pMessage);   // 0x0000000141170BC0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1411907F0;
bool sub_00000001411907F0(::google::protobuf::io::CodedInputStream* input, Msg_1411907F0* value);   // 0x00000001411907F0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141191B80(void* pField);   // 0x0000000141191B80
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141190910;
bool sub_0000000141190910(::google::protobuf::io::CodedInputStream* input, Msg_141190910* value);   // 0x0000000141190910
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141191C70(void* pField);   // 0x0000000141191C70
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141190A30;
bool sub_0000000141190A30(::google::protobuf::io::CodedInputStream* input, Msg_141190A30* value);   // 0x0000000141190A30
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141191D20(void* pField);   // 0x0000000141191D20
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Object_14117A9E0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x000000014117AB40
};
void* sub_0000000141170C80(void* pMessage);   // 0x0000000141170C80
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_0000000141180360(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x0000000141180360
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_141180360
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_0000000141180360(this, input);
    }
};
void* sub_0000000141170D10(void* pMessage);   // 0x0000000141170D10
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141185F80
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_14117CC00* field1_;   // 0x18
    Object_14117EBA0* field2_;   // 0x20
    Msg_14117F6F0* field3_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Msg_1411907F0> field5_;   // 0x30
    ::google::protobuf::RepeatedPtrField< Msg_141190910> field6_;   // 0x48
    ::google::protobuf::RepeatedPtrField< Msg_141190A30> field7_;   // 0x60
    Object_14117A9E0* field8_;   // 0x78
    Msg_141180360* field9_;   // 0x80

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline Msg_14117CC00* mutable_field1() {
      set_has_field1();
      if (field1_ == NULL) {
        void* pMemory = GetAllocator()->Allocate(0x80, 16);
        field1_ = pMemory == NULL ? NULL : static_cast<Msg_14117CC00*>(sub_000000014117C650(pMemory));
      }
      return field1_;
    }
    inline Object_14117EBA0* mutable_field2() { return static_cast<Object_14117EBA0*>(sub_0000000141170B30(this)); }
    inline Msg_14117F6F0* mutable_field3() { return static_cast<Msg_14117F6F0*>(sub_0000000141170BC0(this)); }
    inline Msg_1411907F0* add_field5() { return static_cast<Msg_1411907F0*>(sub_0000000141191B80(&field5_)); }
    inline Msg_141190910* add_field6() { return static_cast<Msg_141190910*>(sub_0000000141191C70(&field6_)); }
    inline Msg_141190A30* add_field7() { return static_cast<Msg_141190A30*>(sub_0000000141191D20(&field7_)); }
    inline Object_14117A9E0* mutable_field8() { return static_cast<Object_14117A9E0*>(sub_0000000141170C80(this)); }
    inline Msg_141180360* mutable_field9() { return static_cast<Msg_141180360*>(sub_0000000141170D10(this)); }
};

// 0x0000000141185F80
bool sub_0000000141185F80(Message_141185F80* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field3()));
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
          DO_(sub_00000001411907F0(input, pThis->add_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(42)) goto parse_field5;
        if (input->ExpectTag(50)) goto parse_field6;
        break;
      }

      // field 6 (msg)
      case 6: {
        if (tag == 50) {
         parse_field6:
          DO_(sub_0000000141190910(input, pThis->add_field6()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(50)) goto parse_field6;
        if (input->ExpectTag(58)) goto parse_field7;
        break;
      }

      // field 7 (msg)
      case 7: {
        if (tag == 58) {
         parse_field7:
          DO_(sub_0000000141190A30(input, pThis->add_field7()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(58)) goto parse_field7;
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
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // field 9 (msg)
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_(::google::protobuf::internal::WireFormatLite::ReadMessageNoVirtual(
                input, pThis->mutable_field9()));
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
