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

class Message_1411C77B0 : public ::google::protobuf::Message
{
public:
    inline bool has_case1() const { return union_18_case_ == 1; }
    inline bool case1() const { return union_18_.case1_; }
    inline bool has_case2() const { return union_18_case_ == 2; }
    inline ::google::protobuf::uint64 case2() const { return union_18_.case2_; }
    inline bool has_case3() const { return union_18_case_ == 3; }
    inline double case3() const { return union_18_.case3_; }
    inline bool has_case4() const { return union_18_case_ == 4; }
    inline const ::google::protobuf::string& case4() const { return *union_18_.case4_; }
    inline bool has_case5() const { return union_18_case_ == 5; }
    inline const ::google::protobuf::string& case5() const { return *union_18_.case5_; }
    inline bool has_case6() const { return union_18_case_ == 6; }
    inline ::google::protobuf::uint64 case6() const { return union_18_.case6_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    union { bool case1_; ::google::protobuf::uint64 case2_; double case3_; ::google::protobuf::string* case4_; ::google::protobuf::string* case5_; ::google::protobuf::uint64 case6_; } union_18_;   // 0x18
    ::google::protobuf::uint32 union_18_case_;   // 0x20
};

// 0x00000001411C75D0
void Message_1411C77B0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional bool case1 = 1;
  if (has_case1()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      1, this->case1(), output);
  }

  // optional uint64 case2 = 2;
  if (has_case2()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      2, this->case2(), output);
  }

  // optional double case3 = 3;
  if (has_case3()) {
    ::google::protobuf::internal::WireFormatLite::WriteDouble(
      3, this->case3(), output);
  }

  // optional string case4 = 4;
  if (has_case4()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      4, this->case4(), output);
  }

  // optional bytes case5 = 5;
  if (has_case5()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      5, this->case5(), output);
  }

  // optional uint64 case6 = 6;
  if (has_case6()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      6, this->case6(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
