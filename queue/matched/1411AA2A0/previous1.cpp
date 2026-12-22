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

bool sub_0000000140A6C3F0(::google::protobuf::io::CodedInputStream* input, double* value);   // 0x0000000140A6C3F0
struct Msg_1411AE280;
bool sub_00000001411AE280(::google::protobuf::io::CodedInputStream* input, Msg_1411AE280* value);   // 0x00000001411AE280
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_0000000141199F70(void* pMessage);   // 0x0000000141199F70
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014119A030(void* pMessage);   // 0x000000014119A030
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1411ADED0;
bool sub_00000001411ADED0(::google::protobuf::io::CodedInputStream* input, Msg_1411ADED0* value);   // 0x00000001411ADED0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_00000001411A68D0(void* pMessage);   // 0x00000001411A68D0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
struct Msg_1411ADFF0;
bool sub_00000001411ADFF0(::google::protobuf::io::CodedInputStream* input, Msg_1411ADFF0* value);   // 0x00000001411ADFF0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it
void* sub_000000014119A0F0(void* pMessage);   // 0x000000014119A0F0
// iblis: differs declared with the types this parser uses (protobuf's own), as protoc calls it

struct Message_1411AA2A0
{
    const void* pVtbl;   // 0x00
    ::google::protobuf::UnknownFieldSet _unknown_fields_;   // 0x08
    ::google::protobuf::uint32 _has_bits_[1];   // 0x10
    int _cached_size_;
    double field1_;   // 0x18
    Msg_1411AE280* field2_;   // 0x20
    Msg_1411AE280* field3_;   // 0x28
    Msg_1411ADED0* field4_;   // 0x30
    Msg_1411ADFF0* field5_;   // 0x38
    ::google::protobuf::uint64 field7_;   // 0x40
    ::google::protobuf::uint64 field8_;   // 0x48

    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline Msg_1411AE280* mutable_field2() { return static_cast<Msg_1411AE280*>(sub_0000000141199F70(this)); }
    inline Msg_1411AE280* mutable_field3() { return static_cast<Msg_1411AE280*>(sub_000000014119A030(this)); }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000008u; }
    inline Msg_1411ADED0* mutable_field4() {
      set_has_field4();
      if (field4_ == NULL) {
        void* pMemory = GetAllocator()->Allocate(0x60, 16);
        field4_ = pMemory == NULL ? NULL : static_cast<Msg_1411ADED0*>(sub_00000001411A68D0(pMemory));
      }
      return field4_;
    }
    inline Msg_1411ADFF0* mutable_field5() { return static_cast<Msg_1411ADFF0*>(sub_000000014119A0F0(this)); }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000040u; }
};

// 0x00000001411AA2A0
bool sub_00000001411AA2A0(Message_1411AA2A0* pThis, ::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // field 1 (Double)
      case 1: {
        if (tag == 9) {
          DO_((sub_0000000140A6C3F0(input, &pThis->field1_)));
          pThis->set_has_field1();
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
          DO_(sub_00000001411AE280(input, pThis->mutable_field2()));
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
          DO_(sub_00000001411AE280(input, pThis->mutable_field3()));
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
          DO_(sub_00000001411ADED0(input, pThis->mutable_field4()));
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
          DO_(sub_00000001411ADFF0(input, pThis->mutable_field5()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // field 7 (UInt64)
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field7_))));
          pThis->set_has_field7();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_field8;
        break;
      }

      // field 8 (UInt64)
      case 8: {
        if (tag == 64) {
         parse_field8:
          DO_(((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &pThis->field8_))));
          pThis->set_has_field8();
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
