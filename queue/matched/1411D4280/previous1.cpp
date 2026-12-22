// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_1411D4280 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::Message& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::Message& field_28() const { return field_28_ != NULL ? *field_28_ : *default_instance_->field_28_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_30() const { return field_30_; }
    inline bool has_field_34() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_34() const { return field_34_; }
    inline int field_38_size() const { return field_38_.size(); }
    inline const ::google::protobuf::Message& field_38(int index) const { return field_38_.Get(index); }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint64 field_50() const { return field_50_; }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field_58() const { return field_58_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411D4280* default_instance_;   // 0x0000000141E0FBF0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::Message* field_20_;   // 0x20
    ::google::protobuf::Message* field_28_;   // 0x28
    ::google::protobuf::uint32 field_30_;   // 0x30
    ::google::protobuf::uint32 field_34_;   // 0x34
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_38_;   // 0x38
    ::google::protobuf::uint64 field_50_;   // 0x50
    ::google::protobuf::uint64 field_58_;   // 0x58
};

// 0x00000001411D4280
void Object_1411D4280::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional uint64 field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      1, this->field_18(), output);
  }

  // optional message field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      2, this->field_20(), output);
  }

  // optional message field_28 = 3;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      3, this->field_28(), output);
  }

  // optional uint32 field_30 = 4;
  if (has_field_30()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      4, this->field_30(), output);
  }

  // optional fixed32 field_34 = 5;
  if (has_field_34()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(
      5, this->field_34(), output);
  }

  // repeated message field_38 = 6;
  for (int i = 0; i < this->field_38_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->field_38(i), output);
  }

  // optional uint64 field_50 = 7;
  if (has_field_50()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      7, this->field_50(), output);
  }

  // optional uint64 field_58 = 8;
  if (has_field_58()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      8, this->field_58(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
