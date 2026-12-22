// A protobuf 2.6 generated message's SerializeWithCachedSizes as protoc 2.6.1 writes it..
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_ltcg.h"
#include "google/protobuf/wire_format.h"

class Object_14117A2F0 : public ::google::protobuf::Message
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
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_1c() const { return field_1c_; }
    inline bool has_field_1d() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field_1d() const { return field_1d_; }
    inline bool has_field_1e() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline bool field_1e() const { return field_1e_; }
    inline bool has_field_1f() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline bool field_1f() const { return field_1f_; }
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
    bool field_1c_;   // 0x1c
    bool field_1d_;   // 0x1d
    bool field_1e_;   // 0x1e
    bool field_1f_;   // 0x1f
};

// 0x000000014117A2F0
void Object_14117A2F0::SerializeWithCachedSizes(
    ::google::protobuf::io::CodedOutputStream* output) const {
  // optional bool field_18 = 1;
  if (has_field_18()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      1, this->field_18(), output);
  }

  // optional bool field_19 = 2;
  if (has_field_19()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      2, this->field_19(), output);
  }

  // optional bool field_1a = 3;
  if (has_field_1a()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      3, this->field_1a(), output);
  }

  // optional bool field_1b = 4;
  if (has_field_1b()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      4, this->field_1b(), output);
  }

  // optional bool field_1c = 6;
  if (has_field_1c()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      6, this->field_1c(), output);
  }

  // optional bool field_1d = 7;
  if (has_field_1d()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      7, this->field_1d(), output);
  }

  // optional bool field_1e = 8;
  if (has_field_1e()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      8, this->field_1e(), output);
  }

  // optional bool field_1f = 9;
  if (has_field_1f()) {
    ::google::protobuf::internal::WireFormatLite::WriteBool(
      9, this->field_1f(), output);
  }

  if (!unknown_fields().empty()) {
    ::google::protobuf::internal::WireFormat::SerializeUnknownFields(
        unknown_fields(), output);
  }
}
