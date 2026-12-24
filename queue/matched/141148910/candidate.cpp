// A protobuf 2.6 generated message with one optional uint32 field, number 1: MergePartialFromCodedStream as
// protoc 2.6.1 writes it. The field's read (WireFormatLite::ReadPrimitive<uint32, TYPE_UINT32>) is the out-of-line
// copy LTCG kept at 0x1406A2250.
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/wire_format.h"

bool sub_00000001406A2250(::google::protobuf::io::CodedInputStream* input, ::google::protobuf::uint32* value);   // 0x00000001406A2250

class Object_141148830 : public ::google::protobuf::Message
{
public:
    Object_141148830();
    virtual ~Object_141148830() {}

    Object_141148830* New() const;   // 0x00000001411488A0
    void Clear();   // 0x00000001406E4A70
    bool IsInitialized() const;   // 0x00000001410F14B0
    bool MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input);
    int ByteSize() const;   // 0x0000000141148AA0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;   // 0x00000001411489E0
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* output) const;   // 0x0000000141148A50
    int GetCachedSize() const;   // 0x00000001406A2180
    void CopyFrom(const ::google::protobuf::Message& from);   // 0x00000001406A3350
    void MergeFrom(const ::google::protobuf::Message& from);   // 0x0000000141148B20
    void SetCachedSize(int size) const;   // 0x00000001406A2A60
    ::google::protobuf::Metadata GetMetadata() const;   // 0x0000000141148C60

    inline ::google::protobuf::UnknownFieldSet* mutable_unknown_fields() { return &_unknown_fields_; }

private:
    inline void set_has_value() { _has_bits_[0] |= 0x00000001u; }

    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 value_;
};

// 0x0000000141148910
bool Object_141148830::MergePartialFromCodedStream(::google::protobuf::io::CodedInputStream* input)
{
#define DO_(EXPRESSION) if (!(EXPRESSION)) goto failure
  ::google::protobuf::uint32 tag;
  for (;;) {
    ::std::pair< ::google::protobuf::uint32, bool> p = input->ReadTagWithCutoff(127);
    tag = p.first;
    if (!p.second) goto handle_unusual;
    switch (::google::protobuf::internal::WireFormatLite::GetTagFieldNumber(tag)) {
      // optional uint32 value = 1;
      case 1: {
        if (tag == 8) {
          DO_((sub_00000001406A2250(input, &value_)));
          set_has_value();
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
