// WireFormatLite::WriteMessageNoVirtualToArray for a protobuf 2.6 generated message, out of line, with its serializer inlined
// as protoc 2.6.1 writes it (drafted by tools/pbtoarray.py from the tags and writers of the original).
#include "google/protobuf/io/coded_stream.h"
#include "google/protobuf/message.h"
#include "google/protobuf/unknown_field_set.h"
#include "google/protobuf/wire_format_lite.h"
#include "google/protobuf/repeated_field.h"
#include "google/protobuf/wire_format_lite_inl.h"
#include "google/protobuf/wire_format_lite_array_ltcg.h"
#include "google/protobuf/wire_format.h"

class Message_1411FDCC0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411FDCC0>(int field_number, const Message_1411FDCC0& value, uint8* target);   // 0x00000001411FDC10
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1412084E0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint64 field_18() const { return field_18_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Message_1411FDCC0& field_20(int index) const { return field_20_.Get(index); }
    inline bool has_field_38() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline const ::google::protobuf::string& field_38() const { return *field_38_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline const ::google::protobuf::string& field_40() const { return *field_40_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline const ::google::protobuf::string& field_48() const { return *field_48_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline bool field_50() const { return field_50_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint64 field_18_;   // 0x18
    ::google::protobuf::RepeatedPtrField< Message_1411FDCC0 > field_20_;   // 0x20
    ::google::protobuf::string* field_38_;   // 0x38
    ::google::protobuf::string* field_40_;   // 0x40
    ::google::protobuf::string* field_48_;   // 0x48
    bool field_50_;   // 0x50
};

__forceinline ::google::protobuf::uint8* Message_1412084E0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint64 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(1, this->field_18(), target);
  }

  // repeated .Message_1411FDCC0 field_20 = 2;
  for (int i = 0; i < this->field_20_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        2, this->field_20(i), target);
  }

  // optional string field_38 = 3;
  if (has_field_38()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(3, this->field_38(), target);
  }

  // optional string field_40 = 4;
  if (has_field_40()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(4, this->field_40(), target);
  }

  // optional string field_48 = 5;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(5, this->field_48(), target);
  }

  // optional bool field_50 = 6;
  if (has_field_50()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(6, this->field_50(), target);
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
// 0x00000001412084E0
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1412084E0>(int field_number, const Message_1412084E0& value, uint8* target)
{
  target = WriteTagToArray(2, WIRETYPE_LENGTH_DELIMITED, target);   // the one its caller passes (LTCG)
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1412084E0::GetCachedSize(), target);
  return value.Message_1412084E0::SerializeWithCachedSizesToArray(target);
}

}  // namespace internal
}  // namespace protobuf
}  // namespace google
