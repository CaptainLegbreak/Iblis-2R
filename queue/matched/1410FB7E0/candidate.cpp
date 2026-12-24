// A protobuf 2.6 generated message's SerializeWithCachedSizesToArray
// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_1410FB920 : public ::google::protobuf::Message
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
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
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

// 0x00000001410FB7E0
::google::protobuf::uint8* Message_1410FB920::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional string field_18 = 3;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(3, this->field_18(), target);
  }

  // optional uint32 field_20 = 4;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(4, this->field_20(), target);
  }

  // optional uint32 field_24 = 5;
  if (has_field_24()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(5, this->field_24(), target);
  }

  // optional bool field_38 = 6;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->field_38(), target);
  }

  // optional bool field_39 = 7;
  if (has_field_39()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->field_39(), target);
  }

  // repeated bool field_28 = 8;
  for (int i = 0; i < this->field_28_size(); i++) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(8, this->field_28(i), target);
  }

  // optional bool field_3a = 9;
  if (has_field_3a()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(9, this->field_3a(), target);
  }

  // optional bool field_3b = 10;
  if (has_field_3b()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(10, this->field_3b(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
