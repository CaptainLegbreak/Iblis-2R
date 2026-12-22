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

class Message_141199B20 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141199B20>(int field_number, const Message_141199B20& value, uint8* target);   // 0x0000000141199A20
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141299770_30 : public ::google::protobuf::Message
{
public:
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::int32 field_30() const { return field_30_; }
    inline int field_18_size() const { return field_18_.size(); }
    inline const Message_141199B20& field_18(int index) const { return field_18_.Get(index); }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::RepeatedPtrField< Message_141199B20 > field_18_;   // 0x18
    ::google::protobuf::int32 field_30_;   // 0x30
};

__forceinline ::google::protobuf::uint8* Message_141299770_30::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional int32 field_30 = 1;
  if (has_field_30()) {
    target = ::google::protobuf::internal::Inline_WriteInt32ToArray(1, this->field_30(), target);
  }

  // repeated .Message_141199B20 field_18 = 2;
  for (int i = 0; i < this->field_18_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_18(i), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_141299770_30>(int field_number, const Message_141299770_30& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_141299770_30::GetCachedSize(), target);
  return value.Message_141299770_30::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141299770 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_28() const { return field_28_; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_2c() const { return field_2c_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_40() const { return field_40_; }
    inline bool has_field_30() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline const Message_141299770_30& field_30() const { return field_30_ != NULL ? *field_30_ : *default_instance_->field_30_; }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_141299770* default_instance_;   // 0x0000000141E10418
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::uint32 field_28_;   // 0x28
    ::google::protobuf::uint32 field_2c_;   // 0x2C
    Message_141299770_30* field_30_;   // 0x30
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::uint32 field_40_;   // 0x40
};

// 0x0000000141299580
::google::protobuf::uint8* Message_141299770::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint32 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->field_18(), target);
  }

  // optional uint32 field_1c = 2;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->field_1c(), target);
  }

  // optional string field_20 = 3;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(3, this->field_20(), target);
  }

  // optional fixed32 field_28 = 4;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(4, this->field_28(), target);
  }

  // optional fixed32 field_2c = 5;
  if (has_field_2c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(5, this->field_2c(), target);
  }

  // optional uint32 field_40 = 6;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(6, this->field_40(), target);
  }

  // optional .Message_141299770_30 field_30 = 7;
  if (has_field_30()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        7, this->field_30(), target);
  }

  // optional string field_38 = 8;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(8, this->field_38(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
