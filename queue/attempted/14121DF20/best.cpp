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

class Message_14121DF20 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::Message& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::Message& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field_28() const { return field_28_; }
    inline int field_30_size() const { return field_30_.size(); }
    inline ::google::protobuf::uint32 field_30(int index) const { return field_30_.Get(index); }
    inline int field_40_size() const { return field_40_.size(); }
    inline const ::google::protobuf::Message& field_40(int index) const { return field_40_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_14121DF20* default_instance_;   // 0x0000000141E0FF68
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::Message* field_18_;   // 0x18
    ::google::protobuf::Message* field_20_;   // 0x20
    ::google::protobuf::uint64 field_28_;   // 0x28
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_30_;   // 0x30
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_40_;   // 0x40
};

// 0x000000014121DF20
void Message_14121DF20::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional message field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_18(), output);
  }

  // optional message field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->field_20(), output);
  }

  // optional uint64 field_28 = 3;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      3, this->field_28(), output);
  }

  // repeated fixed32 field_30 = 4;
  for (int i = 0; i < this->field_30_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(
      4, this->field_30(i), output);
  }

  // repeated message field_40 = 6;
  for (int i = 0; i < this->field_40_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->field_40(i), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
