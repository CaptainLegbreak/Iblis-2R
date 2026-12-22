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

class Message_1412895B0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_case10() const { return union_38_case_ == 10; }
    inline const ::google::protobuf::string& case10() const { return *union_38_.case10_; }
    inline bool has_case11() const { return union_38_case_ == 11; }
    inline const ::google::protobuf::string& case11() const { return *union_38_.case11_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::string* field_30_;   // 0x30
    union { ::google::protobuf::string* case10_; ::google::protobuf::string* case11_; } union_38_;   // 0x38
    ::google::protobuf::uint32 union_38_case_;   // 0x40
};

// 0x0000000141289400
void Message_1412895B0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional bytes field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      1, this->field_18(), output);
  }

  // optional string field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->field_20(), output);
  }

  // optional string field_28 = 3;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->field_28(), output);
  }

  // optional string case10 = 10;
  if (has_case10()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      10, this->case10(), output);
  }

  // optional string case11 = 11;
  if (has_case11()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      11, this->case11(), output);
  }

  // optional string field_30 = 12;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      12, this->field_30(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
