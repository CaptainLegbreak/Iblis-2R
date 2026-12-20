// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/io/coded_stream_ltcg.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format.h"

class Message_14118E2B0;
bool sub_000000014118E2B0(::google::protobuf::io::CodedInputStream* input, Message_14118E2B0* value);   // 0x000000014118E2B0

enum Object_141200690_Field3 {
  Object_141200690_Field3_0 = 0,
  Object_141200690_Field3_1 = 1
};

inline bool Object_141200690_Field3_IsValid(int value) {
  switch(value) {
    case 0:
    case 1:
      return true;
    default:
      return false;
  }
}

// the message whose vtable at slot 0 has 0x0000000141200690 (its deleting destructor)
class Object_141200690 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }
    Message_14118E2B0* GetChild();   // 0x0000000140C356E0
    Message_14118E2B0* mutable_field2();   // 0x00000001411200A0
    inline void set_field3(Object_141200690_Field3 value) {
      assert(Object_141200690_Field3_IsValid(value));
      set_has_field3();
      field3_ = value;
    }

    Object_141200690();

    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);

private:
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_14118E2B0* field1_;
    Message_14118E2B0* field2_;
    Object_141200690_Field3 field3_;
};

// 0x0000000141200860
bool Object_141200690::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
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
          DO_(sub_000000014118E2B0(input, GetChild()));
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
          DO_(sub_000000014118E2B0(input, mutable_field2()));
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional enum Object_141200690_Field3 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          int value;
          DO_((::google::protobuf::internal::WireFormatLite::ReadPrimitive<
                   int, ::google::protobuf::internal::WireFormatLite::TYPE_ENUM>(
                 input, &value)));
          if (Object_141200690_Field3_IsValid(value)) {
            set_field3(static_cast< Object_141200690_Field3 >(value));
          } else {
            mutable_unknown_fields()->AddVarint(3, value);
          }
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
