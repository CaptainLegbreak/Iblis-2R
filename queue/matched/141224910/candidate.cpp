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

class Message_141224A00 : public ::google::protobuf::Message
{
public:
    inline int field_18_size() const { return field_18_.size(); }
    inline ::google::protobuf::uint32 field_18(int index) const { return field_18_.Get(index); }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_2c() const { return field_2c_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_30() const { return field_30_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedField< ::google::protobuf::uint32 > field_18_;   // 0x18
    mutable int _field_18_cached_byte_size_;   // 0x28
    ::google::protobuf::uint32 field_2c_;   // 0x2C
    ::google::protobuf::uint32 field_30_;   // 0x30
};

// 0x0000000141224910
::google::protobuf::uint8* Message_141224A00::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // repeated uint32 field_18 = 1 [packed = true];
  if (this->field_18_size() > 0) {
    target = ::google::protobuf::internal::WireFormatLite::WriteTagToArray(
      1,
      ::google::protobuf::internal::WireFormatLite::WIRETYPE_LENGTH_DELIMITED,
      target);
    target = ::google::protobuf::io::CodedOutputStream::WriteVarint32ToArray(
      _field_18_cached_byte_size_, target);
  }
  for (int i = 0; i < this->field_18_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteUInt32NoTagToArray(this->field_18(i), target);
  }

  // optional uint32 field_2c = 2;
  if (has_field_2c()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(2, this->field_2c(), target);
  }

  // optional uint32 field_30 = 3;
  if (has_field_30()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(3, this->field_30(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
