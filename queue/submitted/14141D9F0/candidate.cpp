// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it (drafted by
// tools/pbserialize.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_14141DC00 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field_18() const { return field_18_; }
    inline bool has_case2() const { return union_20_case_ == 2; }
    inline ::google::protobuf::uint64 case2() const { return union_20_.case2_; }
    inline bool has_case3() const { return union_20_case_ == 3; }
    inline const ::google::protobuf::Message& case3() const { return *union_20_.case3_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::int32 field_18_;   // 0x18
    union { ::google::protobuf::uint64 case2_; ::google::protobuf::Message* case3_; } union_20_;   // 0x20
    ::google::protobuf::uint32 union_20_case_;   // 0x28
};

// 0x000000014141D9F0
void Object_14141DC00::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional int32 field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      1, this->field_18(), output);
  }

  // optional uint64 case2 = 2;
  if (has_case2()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      2, this->case2(), output);
  }

  // optional message case3 = 3;
  if (has_case3()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->case3(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
