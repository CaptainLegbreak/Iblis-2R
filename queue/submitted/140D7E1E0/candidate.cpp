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

class Message_140D7E670 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::Message& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const ::google::protobuf::Message& field_20(int index) const { return field_20_.Get(index); }
    inline int field_38_size() const { return field_38_.size(); }
    inline const ::google::protobuf::Message& field_38(int index) const { return field_38_.Get(index); }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field_50() const { return field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint64 field_58() const { return field_58_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::Message& field_60() const { return field_60_ != NULL ? *field_60_ : *default_instance_->field_60_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_140D7E670* default_instance_;   // 0x0000000141DEB900
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::Message* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_38_;   // 0x38
    ::google::protobuf::uint64 field_50_;   // 0x50
    ::google::protobuf::uint64 field_58_;   // 0x58
    ::google::protobuf::Message* field_60_;   // 0x60
};

// 0x0000000140D7E1E0
void Message_140D7E670::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional message field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_18(), output);
  }

  // repeated message field_20 = 2;
  for (int i = 0; i < this->field_20_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->field_20(i), output);
  }

  // repeated message field_38 = 3;
  for (int i = 0; i < this->field_38_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->field_38(i), output);
  }

  // optional uint64 field_50 = 4;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      4, this->field_50(), output);
  }

  // optional uint64 field_58 = 5;
  if (has_field_58()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      5, this->field_58(), output);
  }

  // optional message field_60 = 6;
  if (has_field_60()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->field_60(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
