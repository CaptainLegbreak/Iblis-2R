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

class Message_14118FC60 : public ::google::protobuf::Message
{
};

namespace google {
namespace protobuf {
namespace internal {
template <>
uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_14118FC60>(int field_number, const Message_14118FC60& value, uint8* target);   // 0x000000014118FB90
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_141181340 : public ::google::protobuf::Message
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
    inline const Message_14118FC60& field_28(int index) const { return field_28_.Get(index); }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint32 field_48() const { return field_48_; }
    inline bool has_field_40() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline ::google::protobuf::uint64 field_40() const { return field_40_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    bool field_18_;   // 0x18
    bool field_19_;   // 0x19
    bool field_1a_;   // 0x1A
    bool field_1b_;   // 0x1B
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::RepeatedPtrField< Message_14118FC60 > field_28_;   // 0x28
    ::google::protobuf::uint64 field_40_;   // 0x40
    ::google::protobuf::uint32 field_48_;   // 0x48
};

// 0x00000001411811C0
::google::protobuf::uint8* Message_141181340::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional bool field_18 = 4;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(4, this->field_18(), target);
  }

  // optional bool field_19 = 5;
  if (has_field_19()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(5, this->field_19(), target);
  }

  // optional bool field_1a = 6;
  if (has_field_1a()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(6, this->field_1a(), target);
  }

  // optional bool field_1b = 7;
  if (has_field_1b()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteBoolToArray(7, this->field_1b(), target);
  }

  // optional string field_20 = 8;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(8, this->field_20(), target);
  }

  // optional fixed32 field_1c = 9;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteFixed32ToArray(9, this->field_1c(), target);
  }

  // repeated .Message_14118FC60 field_28 = 10;
  for (int i = 0; i < this->field_28_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        10, this->field_28(i), target);
  }

  // optional uint32 field_48 = 11;
  if (has_field_48()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(11, this->field_48(), target);
  }

  // optional uint64 field_40 = 12;
  if (has_field_40()) {
    target = ::google::protobuf::internal::Inline_WriteUInt64ToArray(12, this->field_40(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
