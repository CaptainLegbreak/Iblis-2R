// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class Message_1411AD4B0;
bool sub_00000001411AD4B0(::google::protobuf::io::CodedInputStream* input, Message_1411AD4B0* value);   // 0x00000001411AD4B0
class Message_1411A97D0;
bool sub_00000001411AE280(::google::protobuf::io::CodedInputStream* input, Message_1411A97D0* value);   // 0x00000001411AE280

// the message whose vtable at slot 0 has 0x00000001411AB8D0 (its deleting destructor)
class Object_1411AB8D0 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_1411AD4B0* mutable_field2();   // 0x0000000141103540
    Message_1411A97D0* mutable_field3();   // 0x0000000141199F70
    Message_1411A97D0* mutable_field4();   // 0x000000014119A030

    Object_1411AB8D0();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field7() { _has_bits_[0] |= 0x00000008u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411AD4B0* field2_;
    Message_1411A97D0* field3_;
    Message_1411A97D0* field4_;
    ::google::protobuf::uint64 field7_;
};

// 0x00000001411ABAD0
bool Object_1411AB8D0::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional Message_1411AD4B0 field2 = 2;
      case 2: {
        if (tag == 18) {
          DO_(sub_00000001411AD4B0(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(26)) goto parse_field3;
        break;
      }

      // optional Message_1411A97D0 field3 = 3;
      case 3: {
        if (tag == 26) {
         parse_field3:
          DO_(sub_00000001411AE280(input, mutable_field3()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(34)) goto parse_field4;
        break;
      }

      // optional Message_1411A97D0 field4 = 4;
      case 4: {
        if (tag == 34) {
         parse_field4:
          DO_(sub_00000001411AE280(input, mutable_field4()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(56)) goto parse_field7;
        break;
      }

      // optional uint64 field7 = 7;
      case 7: {
        if (tag == 56) {
         parse_field7:
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   ::google::protobuf::uint64, ::google::protobuf::internal::WireFormatLite::TYPE_UINT64>(
                 input, &field7_)));
          set_has_field7();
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
