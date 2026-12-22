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

class Message_14117FE40 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_24() const { return field_24_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_38() const { return field_38_; }
    inline bool has_field_39() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_39() const { return field_39_; }
    inline int field_28_size() const { return field_28_.size(); }
    inline bool field_28(int index) const { return field_28_.Get(index); }
    inline bool has_field_3a() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field_3a() const { return field_3a_; }
    inline bool has_field_3b() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool field_3b() const { return field_3b_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::uint32 field_20_;   // 0x20
    ::google::protobuf::uint32 field_24_;   // 0x24
    ::google::protobuf::RepeatedField< bool > field_28_;   // 0x28
    bool field_38_;   // 0x38
    bool field_39_;   // 0x39
    bool field_3a_;   // 0x3A
    bool field_3b_;   // 0x3B
};

// 0x000000014117FB40
void Message_14117FE40::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional string field_18 = 3;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->field_18(), output);
  }

  // optional uint32 field_20 = 4;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      4, this->field_20(), output);
  }

  // optional uint32 field_24 = 5;
  if (has_field_24()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      5, this->field_24(), output);
  }

  // optional bool field_38 = 6;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      6, this->field_38(), output);
  }

  // optional bool field_39 = 7;
  if (has_field_39()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      7, this->field_39(), output);
  }

  // repeated bool field_28 = 8;
  for (int i = 0; i < this->field_28_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      8, this->field_28(i), output);
  }

  // optional bool field_3a = 9;
  if (has_field_3a()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      9, this->field_3a(), output);
  }

  // optional bool field_3b = 10;
  if (has_field_3b()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      10, this->field_3b(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
