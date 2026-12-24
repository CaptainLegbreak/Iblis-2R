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

class Message_14110A2F0 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14110A2F0>(int field_number, const Message_14110A2F0& value, uint8* target);   // 0x000000014110A220
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1410F4C10_58 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
};

__forceinline ::google::protobuf::uint8* Message_1410F4C10_58::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional fixed32 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(1, this->field_18(), target);
  }

  // optional fixed32 field_1c = 2;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(2, this->field_1c(), target);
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1410F4C10_58>(int field_number, const Message_1410F4C10_58& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1410F4C10_58::GetCachedSize(), target);
  return value.Message_1410F4C10_58::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1410F4C10 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_50() const { return field_50_; }
    inline int field_20_size() const { return field_20_.size(); }
    inline const Message_14110A2F0& field_20(int index) const { return field_20_.Get(index); }
    inline int field_38_size() const { return field_38_.size(); }
    inline const Message_14110A2F0& field_38(int index) const { return field_38_.Get(index); }
    inline int field_58_size() const { return field_58_.size(); }
    inline const Message_1410F4C10_58& field_58(int index) const { return field_58_.Get(index); }
    inline bool has_field_54() const { return (_has_bits_[0] & 0x00000040u) != 0; }
    inline ::google::protobuf::uint32 field_54() const { return field_54_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::RepeatedPtrField< Message_14110A2F0 > field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_14110A2F0 > field_38_;   // 0x38
    ::google::protobuf::uint32 field_50_;   // 0x50
    ::google::protobuf::uint32 field_54_;   // 0x54
    ::google::protobuf::RepeatedPtrField< Message_1410F4C10_58 > field_58_;   // 0x58
};

// 0x00000001410F4A20
::google::protobuf::uint8* Message_1410F4C10::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional fixed32 field_18 = 2;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(2, this->field_18(), target);
  }

  // optional fixed32 field_1c = 3;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(3, this->field_1c(), target);
  }

  // optional fixed32 field_50 = 4;
  if (has_field_50()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(4, this->field_50(), target);
  }

  // repeated .Message_14110A2F0 field_20 = 7;
  for (int i = 0; i < this->field_20_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        7, this->field_20(i), target);
  }

  // repeated .Message_14110A2F0 field_38 = 9;
  for (int i = 0; i < this->field_38_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        9, this->field_38(i), target);
  }

  // repeated .Message_1410F4C10_58 field_58 = 11;
  for (int i = 0; i < this->field_58_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        11, this->field_58(i), target);
  }

  // optional fixed32 field_54 = 12;
  if (has_field_54()) {
    target = ::google::protobuf::internal::Inline_WriteFixed32ToArray(12, this->field_54(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
