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

bool sub_00000001410F86E0(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x00000001410F86E0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1410F86E0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001410F86E0(this, input);
    }
};
void* Message_1410F8130(void* pMessage);   // 0x00000001410F8130
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Object_1410FA680
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001410FA7F0
};
void* sub_00000001410EC680(void* pMessage);   // 0x00000001410EC680
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_00000001410FB1D0(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x00000001410FB1D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1410FB1D0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001410FB1D0(this, input);
    }
};
void* sub_00000001410EC710(void* pMessage);   // 0x00000001410EC710
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14110C240;
bool sub_000000014110C240(::google::protobuf::io::CodedInputStream* input, Msg_14110C240* value);   // 0x000000014110C240
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014110D5D0(void* pField);   // 0x000000014110D5D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14110C360;
bool sub_000000014110C360(::google::protobuf::io::CodedInputStream* input, Msg_14110C360* value);   // 0x000000014110C360
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014110D6C0(void* pField);   // 0x000000014110D6C0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_14110C480;
bool sub_000000014110C480(::google::protobuf::io::CodedInputStream* input, Msg_14110C480* value);   // 0x000000014110C480
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014110D770(void* pField);   // 0x000000014110D770
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Object_1410F64C0
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);   // 0x00000001410F6620
};
void* sub_00000001410EC7D0(void* pMessage);   // 0x00000001410EC7D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
bool sub_00000001410FBE40(void* pThis, ::google::protobuf::io::CodedInputStream* input);   // 0x00000001410FBE40
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1410FBE40
{
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
    {
        return sub_00000001410FBE40(this, input);
    }
};
void* sub_00000001410EC860(void* pMessage);   // 0x00000001410EC860
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_141101A60
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    Msg_1410F86E0* field1_;   // 0x18
    Object_1410FA680* field2_;   // 0x20
    Msg_1410FB1D0* field3_;   // 0x28
    ::google::protobuf::RepeatedPtrField< Msg_14110C240> field5_;   // 0x30
    ::google::protobuf::RepeatedPtrField< Msg_14110C360> field6_;   // 0x48
    ::google::protobuf::RepeatedPtrField< Msg_14110C480> field7_;   // 0x60
    Object_1410F64C0* field8_;   // 0x78
    Msg_1410FBE40* field9_;   // 0x80

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline Msg_1410F86E0* mutable_field1() {
      set_has_field1();
      if (field1_ == NULL) {
        void* pMemory = GetAllocator()->Allocate(0x80, 16);
        field1_ = pMemory == NULL ? NULL : static_cast<Msg_1410F86E0*>(Message_1410F8130(pMemory));
      }
      return field1_;
    }
    inline Object_1410FA680* mutable_field2() { return static_cast<Object_1410FA680*>(sub_00000001410EC680(this)); }
    inline Msg_1410FB1D0* mutable_field3() { return static_cast<Msg_1410FB1D0*>(sub_00000001410EC710(this)); }
    inline Msg_14110C240* add_field5() { return static_cast<Msg_14110C240*>(sub_000000014110D5D0(&field5_)); }
    inline Msg_14110C360* add_field6() { return static_cast<Msg_14110C360*>(sub_000000014110D6C0(&field6_)); }
    inline Msg_14110C480* add_field7() { return static_cast<Msg_14110C480*>(sub_000000014110D770(&field7_)); }
    inline Object_1410F64C0* mutable_field8() { return static_cast<Object_1410F64C0*>(sub_00000001410EC7D0(this)); }
    inline Msg_1410FBE40* mutable_field9() { return static_cast<Msg_1410FBE40*>(sub_00000001410EC860(this)); }
};

// 0x0000000141101A60
bool sub_0000000141101A60(Message_141101A60* pThis, ::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_000000014110C240(input, pThis->add_field5()));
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
          DO_(sub_000000014110C360(input, pThis->add_field6()));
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
          DO_(sub_000000014110C480(input, pThis->add_field7()));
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
