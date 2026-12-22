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

class Message_141198340 : public ::google::protobuf::Message
{
public:
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool field_58() const { return field_58_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline double field_20() const { return field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_30() const { return *field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field_48() const { return field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline const ::google::protobuf::Message& field_50() const { return field_50_ != NULL ? *field_50_ : *default_instance_->field_50_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141198340* default_instance_;   // 0x0000000141E0F990
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    double field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::string* field_30_;   // 0x30
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::uint64 field_48_;   // 0x48
    ::google::protobuf::Message* field_50_;   // 0x50
    bool field_58_;   // 0x58
};

// 0x0000000141198000
void Message_141198340::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional bool field_58 = 2;
  if (has_field_58()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      2, this->field_58(), output);
  }

  // optional uint64 field_18 = 3;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      3, this->field_18(), output);
  }

  // optional double field_20 = 4;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteDouble(
      4, this->field_20(), output);
  }

  // optional string field_28 = 5;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      5, this->field_28(), output);
  }

  // optional bytes field_30 = 6;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      6, this->field_30(), output);
  }

  // optional bytes field_38 = 7;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteBytesMaybeAliased(
      7, this->field_38(), output);
  }

  // optional string field_40 = 8;
  if (has_field_40()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->field_40(), output);
  }

  // optional uint64 field_48 = 9;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      9, this->field_48(), output);
  }

  // optional message field_50 = 10;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->field_50(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
