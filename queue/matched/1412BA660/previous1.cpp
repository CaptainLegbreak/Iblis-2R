// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_1412BA660 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::Message& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_60() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::int32 field_60() const { return field_60_; }
    inline int field_28_size() const { return field_28_.size(); }
    inline const ::google::protobuf::Message& field_28(int index) const { return field_28_.Get(index); }
    inline int field_40_size() const { return field_40_.size(); }
    inline const ::google::protobuf::Message& field_40(int index) const { return field_40_.Get(index); }
    inline bool has_field_58() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline const ::google::protobuf::string& field_58() const { return *field_58_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Object_1412BA660* default_instance_;   // 0x0000000141E10518
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::Message* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_28_;   // 0x28
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_40_;   // 0x40
    ::google::protobuf::string* field_58_;   // 0x58
    ::google::protobuf::int32 field_60_;   // 0x60
};

// 0x00000001412BA660
void Object_1412BA660::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional message field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      1, this->field_18(), output);
  }

  // optional string field_20 = 2;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      2, this->field_20(), output);
  }

  // optional int32 field_60 = 3;
  if (has_field_60()) {
    ::google::protobuf::internal::WireFormatLite::WriteInt32(
      3, this->field_60(), output);
  }

  // repeated message field_28 = 4;
  for (int i = 0; i < this->field_28_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      4, this->field_28(i), output);
  }

  // repeated message field_40 = 5;
  for (int i = 0; i < this->field_40_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      5, this->field_40(i), output);
  }

  // optional string field_58 = 6;
  if (has_field_58()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      6, this->field_58(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
