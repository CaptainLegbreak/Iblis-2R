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

class Message_141105D60 : public ::google::protobuf::Message
{
public:
    inline bool has_case1() const { return union_18_case_ == 1; }
    inline const ::google::protobuf::Message& case1() const { return *union_18_.case1_; }
    inline bool has_case2() const { return union_18_case_ == 2; }
    inline ::google::protobuf::uint32 case2() const { return union_18_.case2_; }
    inline bool has_case3() const { return union_18_case_ == 3; }
    inline const ::google::protobuf::string& case3() const { return *union_18_.case3_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { ::google::protobuf::Message* case1_; ::google::protobuf::uint32 case2_; ::google::protobuf::string* case3_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

// 0x0000000141105BF0
void Message_141105D60::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional message case1 = 1;
  if (has_case1()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->case1(), output);
  }

  // optional fixed32 case2 = 2;
  if (has_case2()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(
      2, this->case2(), output);
  }

  // optional string case3 = 3;
  if (has_case3()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->case3(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
