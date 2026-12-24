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

class Message_14122F460 : public ::google::protobuf::Message
{
public:
    inline bool has_field_4c() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_4c() const { return field_4c_; }
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const ::google::protobuf::string& field_20(int index) const { return field_20_.Get(index); }
    inline int field_38_size() const { return field_38_.size(); }
    inline ::google::protobuf::uint32 field_38(int index) const { return field_38_.Get(index); }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline bool field_50() const { return field_50_; }
    inline bool has_field_51() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field_51() const { return field_51_; }
    inline bool has_field_84() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field_84() const { return field_84_; }
    inline int field_58_size() const { return field_58_.size(); }
    inline ::google::protobuf::uint32 field_58(int index) const { return field_58_.Get(index); }
    inline int field_70_size() const { return field_70_.size(); }
    inline ::google::protobuf::uint32 field_70(int index) const { return field_70_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_20_;   // 0x20
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_38_;   // 0x38
    mutable int _field_38_cached_byte_size_;   // 0x48
    ::google::protobuf::uint32 field_4c_;   // 0x4C
    bool field_50_;   // 0x50
    bool field_51_;   // 0x51
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_58_;   // 0x58
    mutable int _field_58_cached_byte_size_;   // 0x68
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_70_;   // 0x70
    mutable int _field_70_cached_byte_size_;   // 0x80
    ::google::protobuf::uint32 field_84_;   // 0x84
};

// 0x000000014122F1E0
::google::protobuf::uint8* Message_14122F460::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint32 field_4c = 1;
  if (has_field_4c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->field_4c(), target);
  }

  // optional string field_18 = 2;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(2, this->field_18(), target);
  }

  // repeated string field_20 = 3;
  for (int i = 0; i < this->field_20_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(3, this->field_20(i), target);
  }

  // repeated uint32 field_38 = 4 [packed = true];
  if (this->field_38_size() > 0) {
    target = ::google::protobuf::internal::WireFormatLite::WriteTagToArray(
      4,
      ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED,
      target);
    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(
      _field_38_cached_byte_size_, target);
  }
  for (int i = 0; i < this->field_38_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTagToArray(this->field_38(i), target);
  }

  // optional bool field_50 = 5;
  if (has_field_50()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(5, this->field_50(), target);
  }

  // optional bool field_51 = 6;
  if (has_field_51()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(6, this->field_51(), target);
  }

  // optional uint32 field_84 = 7;
  if (has_field_84()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(7, this->field_84(), target);
  }

  // repeated uint32 field_58 = 9 [packed = true];
  if (this->field_58_size() > 0) {
    target = ::google::protobuf::internal::WireFormatLite::WriteTagToArray(
      9,
      ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED,
      target);
    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(
      _field_58_cached_byte_size_, target);
  }
  for (int i = 0; i < this->field_58_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTagToArray(this->field_58(i), target);
  }

  // repeated uint32 field_70 = 10 [packed = true];
  if (this->field_70_size() > 0) {
    target = ::google::protobuf::internal::WireFormatLite::WriteTagToArray(
      10,
      ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED,
      target);
    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(
      _field_70_cached_byte_size_, target);
  }
  for (int i = 0; i < this->field_70_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTagToArray(this->field_70(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
