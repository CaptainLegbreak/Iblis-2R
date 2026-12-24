// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

bool sub_00000001406E4260(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406E4260
bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250

class Object_1410F1B80 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_1410F1B80();
    virtual ~Object_1410F1B80() {}

    Object_1410F1B80* New() const;   // 0x00000001410F1C20
    void Clear();   // 0x00000001406E2710
    bool IsInitialized() const;   // 0x00000001410F2290
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);
    int ByteSize() const;   // 0x00000001410F1F20
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x00000001410F1DF0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x00000001410F1E90
    int GetCachedSize() const;   // 0x00000001406A2180
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x00000001406A3350
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x00000001410F1FC0
    void SetCachedSize(int size) const;   // 0x00000001406A2A60
    ::google::protobuf::Metadata GetMetadata() const;   // 0x00000001410F22A0

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }
    inline void set_has_field3() { _has_bits_[0] |= 0x00000004u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field1_;
    ::google::protobuf::uint32 field2_;
    ::google::protobuf::uint32 field3_;
};

// 0x00000001410F1C90
bool Object_1410F1B80::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional fixed32 field1 = 1;
      case 1: {
        if (tag == 13) {
          DO_((sub_00000001406E4260(input, &field1_)));
          set_has_field1();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(21)) goto parse_field2;
        break;
      }

      // optional fixed32 field2 = 2;
      case 2: {
        if (tag == 21) {
         parse_field2:
          DO_((sub_00000001406E4260(input, &field2_)));
          set_has_field2();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(24)) goto parse_field3;
        break;
      }

      // optional uint32 field3 = 3;
      case 3: {
        if (tag == 24) {
         parse_field3:
          DO_((sub_00000001406A2250(input, &field3_)));
          set_has_field3();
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
