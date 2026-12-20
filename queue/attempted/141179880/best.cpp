// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140753F60(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x0000000140753F60

class Object_141179730 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_141179730();
    virtual ~Object_141179730() {}

    Object_141179730* New() const;   // 0x00000001411797A0
    void Clear();   // 0x0000000141179810
    bool IsInitialized() const;   // 0x00000001400A8580
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);
    int ByteSize() const;   // 0x0000000141179B60
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x0000000141179A20
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x0000000141179AC0
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x0000000141179BE0
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x0000000141179D20

private:
    inline void set_has_field2() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field4() { _has_bits_[0] |= 0x00000004u; }
    inline void set_has_field5() { _has_bits_[0] |= 0x00000008u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field2_;
    ::google::protobuf::uint32 field3_;
    ::google::protobuf::uint32 field4_;
    ::google::protobuf::uint32 field5_;
};

// 0x0000000141179880
bool Object_141179730::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional fixed32 field2 = 2;
      case 2: {
        if (tag == 21) {
          DO_((sub_0000000140753F60(input, &field2_)));
          set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(29)) goto parse_field3;
        break;
      }

      // optional fixed32 field3 = 3;
      case 3: {
        if (tag == 29) {
         parse_field3:
          DO_((sub_0000000140753F60(input, &field3_)));
          set_has_field3();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(37)) goto parse_field4;
        break;
      }

      // optional fixed32 field4 = 4;
      case 4: {
        if (tag == 37) {
         parse_field4:
          DO_((sub_0000000140753F60(input, &field4_)));
          set_has_field4();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(45)) goto parse_field5;
        break;
      }

      // optional fixed32 field5 = 5;
      case 5: {
        if (tag == 45) {
         parse_field5:
          DO_((sub_0000000140753F60(input, &field5_)));
          set_has_field5();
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
