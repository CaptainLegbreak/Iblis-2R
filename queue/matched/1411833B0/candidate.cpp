// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140711F50(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140711F50
class Message_141184660;
bool sub_000000014118FEA0(::google::protobuf::io::CodedInputStream* input, Message_141184660* value);   // 0x000000014118FEA0
class Message_141189EE0;
bool sub_000000014118FFC0(::google::protobuf::io::CodedInputStream* input, Message_141189EE0* value);   // 0x000000014118FFC0
bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60

// the message whose vtable at slot 0 has 0x00000001411831D0 (its deleting destructor)
class Object_1411831D0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_141184660* mutable_field4();   // 0x0000000141170930
    Message_141189EE0* mutable_field9();   // 0x00000001411709F0

    Object_1411831D0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field6() { _has_bits_[0] |= 0x00000008u; }
    inline void set_has_field7() { _has_bits_[0] |= 0x00000010u; }
    inline void set_has_field8() { _has_bits_[0] |= 0x00000020u; }
    inline void set_has_field10() { _has_bits_[0] |= 0x00000080u; }
    inline void set_has_field11() { _has_bits_[0] |= 0x00000100u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_141184660* field4_;
    ::google::protobuf::uint32 field3_;
    bool field5_;
    bool field6_;
    bool field7_;
    bool field11_;
    ::google::protobuf::uint64 field8_;
    Message_141189EE0* field9_;
    ::google::protobuf::uint32 field10_;
};

// 0x00000001411833B0
bool Object_1411831D0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 field3 = 3;
      case 3: {
        if (tag == 24) {
          DO_((sub_0000000140711F50(input, &field3_)));
          set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Message_141184660 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_000000014118FEA0(input, mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(40)) goto parse_field5;
        break;
      }

      // optional bool field5 = 5;
      case 5: {
        if (tag == 40) {
         parse_field5:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field5_)));
          set_has_field5();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(48)) goto parse_field6;
        break;
      }

      // optional bool field6 = 6;
      case 6: {
        if (tag == 48) {
         parse_field6:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field6_)));
          set_has_field6();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // optional bool field7 = 7;
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field7_)));
          set_has_field7();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(64)) goto parse_field8;
        break;
      }

      // optional uint64 field8 = 8;
      case 8: {
        if (tag == 64) {
         parse_field8:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field8_)));
          set_has_field8();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(74)) goto parse_field9;
        break;
      }

      // optional Message_141189EE0 field9 = 9;
      case 9: {
        if (tag == 74) {
         parse_field9:
          DO_(sub_000000014118FFC0(input, mutable_field9()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(85)) goto parse_field10;
        break;
      }

      // optional fixed32 field10 = 10;
      case 10: {
        if (tag == 85) {
         parse_field10:
          DO_((sub_0000000140753F60(input, &field10_)));
          set_has_field10();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(88)) goto parse_field11;
        break;
      }

      // optional bool field11 = 11;
      case 11: {
        if (tag == 88) {
         parse_field11:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   bool, ::google::protobuf::internal::WireFormatLite::TYPE_BOOL>(
                 input, &field11_)));
          set_has_field11();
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
