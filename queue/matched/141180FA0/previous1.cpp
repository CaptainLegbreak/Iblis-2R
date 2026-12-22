// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_141180FA0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline bool field_18() const { return field_18_; }
    inline bool has_field_19() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline bool field_19() const { return field_19_; }
    inline bool has_field_1a() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline bool field_1a() const { return field_1a_; }
    inline bool has_field_1b() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline bool field_1b() const { return field_1b_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline int field_28_size() const { return field_28_.size(); }
    inline const ::google::protobuf::Message& field_28(int index) const { return field_28_.Get(index); }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_48() const { return field_48_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint64 field_40() const { return field_40_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    void SerializeWithCachedSizes(::google::protobuf::io::CodedOutputStream* output) const;
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field_18_;   // 0x18
    bool field_19_;   // 0x19
    bool field_1a_;   // 0x1a
    bool field_1b_;   // 0x1b
    ::google::protobuf::uint32 field_1c_;   // 0x1c
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::Message > field_28_;   // 0x28
    ::google::protobuf::uint64 field_40_;   // 0x40
    ::google::protobuf::uint32 field_48_;   // 0x48
};

// 0x0000000141180FA0
void Object_141180FA0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional bool field_18 = 4;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      4, this->field_18(), output);
  }

  // optional bool field_19 = 5;
  if (has_field_19()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      5, this->field_19(), output);
  }

  // optional bool field_1a = 6;
  if (has_field_1a()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      6, this->field_1a(), output);
  }

  // optional bool field_1b = 7;
  if (has_field_1b()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      7, this->field_1b(), output);
  }

  // optional string field_20 = 8;
  if (has_field_20()) {
    ::google::protobuf::internal::WireFormatLite::WriteStringMaybeAliased(
      8, this->field_20(), output);
  }

  // optional fixed32 field_1c = 9;
  if (has_field_1c()) {
    ::google::protobuf::internal::WireFormatLite::WriteFixed32(
      9, this->field_1c(), output);
  }

  // repeated message field_28 = 10;
  for (int i = 0; i < this->field_28_size(); i++) {
    ::google::protobuf::internal::WireFormatLite::WriteMessageMaybeToArray(
      10, this->field_28(i), output);
  }

  // optional uint32 field_48 = 11;
  if (has_field_48()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt32(
      11, this->field_48(), output);
  }

  // optional uint64 field_40 = 12;
  if (has_field_40()) {
    ::google::protobuf::internal::WireFormatLite::WriteUInt64(
      12, this->field_40(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
