// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_1411A5D30 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::Message& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::Message& field_20() const { return field_20_ != NULL ? *field_20_ : *default_instance_->field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_28() const { return *field_28_; }
    inline bool has_field_80() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::int32 field_80() const { return field_80_; }
    inline int field_30_size() const { return field_30_.size(); }
    inline const ::google::protobuf::Message& field_30(int index) const { return field_30_.Get(index); }
    inline int field_48_size() const { return field_48_.size(); }
    inline const ::google::protobuf::Message& field_48(int index) const { return field_48_.Get(index); }
    inline int field_60_size() const { return field_60_.size(); }
    inline const ::google::protobuf::Message& field_60(int index) const { return field_60_.Get(index); }
    inline bool has_field_78() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::Message& field_78() const { return field_78_ != NULL ? *field_78_ : *default_instance_->field_78_; }
    inline bool has_field_88() const { return _oneof_case_[0] == 110; }
    inline const ::google::protobuf::Message& field_88() const { return has_field_88() ? *field_88_ : *default_instance_->field_88_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1411A5D30* default_instance_;   // 0x0000000141E0F9E0
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::Message* field_18_;   // 0x18
    ::google::protobuf::Message* field_20_;   // 0x20
    ::google::protobuf::string* field_28_;   // 0x28
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_30_;   // 0x30
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_48_;   // 0x48
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_60_;   // 0x60
    ::google::protobuf::Message* field_78_;   // 0x78
    ::google::protobuf::int32 field_80_;   // 0x80
    ::google::protobuf::Message* field_88_;   // 0x88 (oneof)
    ::google::protobuf::uint32 _oneof_case_[1];   // 0x90
};

// 0x00000001411A5D30
void Object_1411A5D30::SerializeWithCachedSizes(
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

  // optional string field_28 = 3;
  if (has_field_28()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      3, this->field_28(), output);
  }

  // optional int32 field_80 = 4;
  if (has_field_80()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      4, this->field_80(), output);
  }

  // repeated message field_30 = 5;
  for (int i = 0; i < this->field_30_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->field_30(i), output);
  }

  // repeated message field_48 = 6;
  for (int i = 0; i < this->field_48_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      6, this->field_48(i), output);
  }

  // repeated message field_60 = 7;
  for (int i = 0; i < this->field_60_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      7, this->field_60(i), output);
  }

  // optional message field_78 = 8;
  if (has_field_78()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      8, this->field_78(), output);
  }

  // message field_88 = 110 (oneof);
  if (has_field_88()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      110, this->field_88(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
