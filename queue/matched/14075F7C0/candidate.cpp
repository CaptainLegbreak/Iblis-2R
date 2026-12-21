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

class Message_14075FCA0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_38() const { return field_38_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const ::google::protobuf::Message& field_20(int index) const { return field_20_.Get(index); }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::Message& field_40() const { return field_40_ != NULL ? *field_40_ : *default_instance_->field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::Message& field_48() const { return field_48_ != NULL ? *field_48_ : *default_instance_->field_48_; }
    inline bool has_field_3c() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::int32 field_3c() const { return field_3c_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::int32 field_58() const { return field_58_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::Message& field_50() const { return field_50_ != NULL ? *field_50_ : *default_instance_->field_50_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14075FCA0* default_instance_;   // 0x0000000141DDCED8
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_20_;   // 0x20
    ::google::protobuf::uint32 field_38_;   // 0x38
    ::google::protobuf::int32 field_3c_;   // 0x3C
    ::google::protobuf::Message* field_40_;   // 0x40
    ::google::protobuf::Message* field_48_;   // 0x48
    ::google::protobuf::Message* field_50_;   // 0x50
    ::google::protobuf::int32 field_58_;   // 0x58
};

// 0x000000014075F7C0
void Message_14075FCA0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional uint32 field_38 = 1;
  if (has_field_38()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      1, this->field_38(), output);
  }

  // optional string field_18 = 2;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->field_18(), output);
  }

  // repeated message field_20 = 3;
  for (int i = 0; i < this->field_20_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->field_20(i), output);
  }

  // optional message field_40 = 4;
  if (has_field_40()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->field_40(), output);
  }

  // optional message field_48 = 5;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->field_48(), output);
  }

  // optional int32 field_3c = 6;
  if (has_field_3c()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      6, this->field_3c(), output);
  }

  // optional int32 field_58 = 7;
  if (has_field_58()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      7, this->field_58(), output);
  }

  // optional message field_50 = 8;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->field_50(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
