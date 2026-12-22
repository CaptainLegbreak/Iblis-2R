// A protobuf 2.6 generated message: MergePartialFromCodedStream as protoc 2.6.1 writes it (drafted by
// tools/pbgen.py from the fields the original reads).
#include "google/protobuf/io/coded_stream.h"
#include "D2R/Allocator.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

bool sub_0000000140A6C3F0(::google::protobuf::io::CodedInputStream* input, double* value);   // 0x0000000140A6C3F0

class Object_1411C5620 : public ::google::protobuf::Message
{
public:
    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

    Object_1411C5620();
    virtual ~Object_1411C5620() {}

    Object_1411C5620* New() const;   // 0x00000001411C56C0
    void Clear();   // 0x0000000141179810
    bool IsInitialized() const;   // 0x0000000140AA5660
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);
    int ByteSize() const;   // 0x00000001411C5940
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x00000001411C5840
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x00000001411C58D0
    int GetCachedSize() const;   // 0x0000000140711E80
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x0000000140713050
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x00000001411C59A0
    void SetCachedSize(int size) const;   // 0x0000000140712760
    ::google::protobuf::Metadata GetMetadata() const;   // 0x00000001411C5C50

private:
    inline void set_has_field1() { _has_bits_[0] |= 0x00000001u; }
    inline void set_has_field2() { _has_bits_[0] |= 0x00000002u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    double field1_;
    double field2_;
};

// 0x00000001411C5730
bool Object_1411C5620::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional double field1 = 1;
      case 1: {
        if (tag == 9) {
          DO_((sub_0000000140A6C3F0(input, &field1_)));
          set_has_field1();
        } else {
          goto handle_unusual;
        }
        if (input->ExpectTag(17)) goto parse_field2;
        break;
      }

      // optional double field2 = 2;
      case 2: {
        if (tag == 17) {
         parse_field2:
          DO_((sub_0000000140A6C3F0(input, &field2_)));
          set_has_field2();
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
