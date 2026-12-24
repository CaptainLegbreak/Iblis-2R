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

class Message_1411281E0 : public ::google::protobuf::Message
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

__forceinline ::google::protobuf::uint8* Message_1411281E0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint32 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->field_18(), target);
  }

  // optional uint32 field_1c = 2;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->field_1c(), target);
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
namespace {

// WireFormatLite::WriteMessageNoVirtualToArray<Message_1411281E0>, defined here so its registers are known, as LTCG knew them.
// 0x0000000141128110
__declspec(noinline) uint8* WriteMessage_141128110(int field_number, const Message_1411281E0& value, uint8* target)
{
  target = WireFormatLite::WriteTagToArray(field_number, WireFormatLite::WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1411281E0::GetCachedSize(), target);
  return value.Message_1411281E0::SerializeWithCachedSizesToArray(target);
}

}  // namespace
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411E7AF0_18 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411281E0& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411E7AF0_18* default_instance_;   // 0x0000000141D21008
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411281E0* field_18_;   // 0x18
    ::google::protobuf::uint64 field_20_;   // 0x20
};

__forceinline ::google::protobuf::uint8* Message_1411E7AF0_18::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_1411281E0 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WriteMessage_141128110(
        1, this->field_18(), target);
  }

  // optional uint64 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(2, this->field_20(), target);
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411E7AF0_18>(int field_number, const Message_1411E7AF0_18& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1411E7AF0_18::GetCachedSize(), target);
  return value.Message_1411E7AF0_18::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411E7AF0 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const Message_1411E7AF0_18& field_18() const { return field_18_ != NULL ? *field_18_ : *default_instance_->field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_20() const { return field_20_; }
    inline bool has_field_24() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_24() const { return field_24_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint32 field_28() const { return field_28_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    static Message_1411E7AF0* default_instance_;   // 0x0000000141D21018
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    Message_1411E7AF0_18* field_18_;   // 0x18
    ::google::protobuf::uint32 field_20_;   // 0x20
    ::google::protobuf::uint32 field_24_;   // 0x24
    ::google::protobuf::uint32 field_28_;   // 0x28
};

__forceinline ::google::protobuf::uint8* Message_1411E7AF0::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional .Message_1411E7AF0_18 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        1, this->field_18(), target);
  }

  // optional uint32 field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->field_20(), target);
  }

  // optional uint32 field_24 = 3;
  if (has_field_24()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(3, this->field_24(), target);
  }

  // optional uint32 field_28 = 4;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(4, this->field_28(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}

namespace {

// Message_1411E7AF0::SerializeWithCachedSizesToArray, defined here so its registers are known, as LTCG knew them.
// 0x00000001411E79B0
__declspec(noinline) ::google::protobuf::uint8* Serialize_1411E79B0(const Message_1411E7AF0* value, ::google::protobuf::uint8* target)
{
    return value->Message_1411E7AF0::SerializeWithCachedSizesToArray(target);
}

}  // namespace

namespace google {
namespace protobuf {
namespace internal {
template <>
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411E7AF0>(int field_number, const Message_1411E7AF0& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1411E7AF0::GetCachedSize(), target);
  return Serialize_1411E79B0(&value, target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411EA210_78 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline const ::google::protobuf::string& field_18() const { return *field_18_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline const ::google::protobuf::string& field_20() const { return *field_20_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint64 field_28() const { return field_28_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    __forceinline ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::string* field_18_;   // 0x18
    ::google::protobuf::string* field_20_;   // 0x20
    ::google::protobuf::uint64 field_28_;   // 0x28
};

__forceinline ::google::protobuf::uint8* Message_1411EA210_78::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional string field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(1, this->field_18(), target);
  }

  // optional string field_20 = 2;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(2, this->field_20(), target);
  }

  // optional uint64 field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(3, this->field_28(), target);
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
__forceinline uint8* WireFormatLite::WriteMessageNoVirtualToArray<Message_1411EA210_78>(int field_number, const Message_1411EA210_78& value, uint8* target) {
  target = WriteTagToArray(field_number, WIRETYPE_LENGTH_DELIMITED, target);
  target = io::CodedOutputStream::WriteVarint32ToArray(value.Message_1411EA210_78::GetCachedSize(), target);
  return value.Message_1411EA210_78::SerializeWithCachedSizesToArray(target);
}
}  // namespace internal
}  // namespace protobuf
}  // namespace google

class Message_1411EA210 : public ::google::protobuf::Message
{
public:
    inline bool has_field_18() const { return (_has_bits_[0] & 0x00000001u) != 0; }
    inline ::google::protobuf::uint32 field_18() const { return field_18_; }
    inline bool has_field_1c() const { return (_has_bits_[0] & 0x00000002u) != 0; }
    inline ::google::protobuf::uint32 field_1c() const { return field_1c_; }
    inline bool has_field_28() const { return (_has_bits_[0] & 0x00000004u) != 0; }
    inline ::google::protobuf::uint32 field_28() const { return field_28_; }
    inline bool has_field_20() const { return (_has_bits_[0] & 0x00000008u) != 0; }
    inline ::google::protobuf::uint64 field_20() const { return field_20_; }
    inline bool has_field_2c() const { return (_has_bits_[0] & 0x00000010u) != 0; }
    inline ::google::protobuf::uint32 field_2c() const { return field_2c_; }
    inline bool has_field_48() const { return (_has_bits_[0] & 0x00000020u) != 0; }
    inline ::google::protobuf::uint32 field_48() const { return field_48_; }
    inline int field_30_size() const { return field_30_.size(); }
    inline const Message_1411E7AF0& field_30(int index) const { return field_30_.Get(index); }
    inline bool has_field_50() const { return (_has_bits_[0] & 0x00000080u) != 0; }
    inline ::google::protobuf::uint64 field_50() const { return field_50_; }
    inline bool has_field_4c() const { return (_has_bits_[0] & 0x00000100u) != 0; }
    inline bool field_4c() const { return field_4c_; }
    inline int field_58_size() const { return field_58_.size(); }
    inline const Message_1411281E0& field_58(int index) const { return field_58_.Get(index); }
    inline bool has_field_a8() const { return (_has_bits_[0] & 0x00000400u) != 0; }
    inline ::google::protobuf::uint32 field_a8() const { return field_a8_; }
    inline bool has_field_70() const { return (_has_bits_[0] & 0x00000800u) != 0; }
    inline const ::google::protobuf::string& field_70() const { return *field_70_; }
    inline int field_78_size() const { return field_78_.size(); }
    inline const Message_1411EA210_78& field_78(int index) const { return field_78_.Get(index); }
    inline int field_90_size() const { return field_90_.size(); }
    inline const ::google::protobuf::string& field_90(int index) const { return field_90_.Get(index); }
    inline bool has_field_b0() const { return (_has_bits_[0] & 0x00004000u) != 0; }
    inline const ::google::protobuf::string& field_b0() const { return *field_b0_; }
    inline bool has_field_b8() const { return (_has_bits_[0] & 0x00008000u) != 0; }
    inline const ::google::protobuf::string& field_b8() const { return *field_b8_; }
    inline bool has_field_ac() const { return (_has_bits_[0] & 0x00010000u) != 0; }
    inline ::google::protobuf::uint32 field_ac() const { return field_ac_; }
    inline bool has_field_c8() const { return (_has_bits_[0] & 0x00020000u) != 0; }
    inline ::google::protobuf::uint32 field_c8() const { return field_c8_; }
    inline bool has_field_c0() const { return (_has_bits_[0] & 0x00040000u) != 0; }
    inline const ::google::protobuf::string& field_c0() const { return *field_c0_; }
    inline const ::google::protobuf::UnknownFieldSet& unknown_fields() const { return _unknown_fields_; }
    ::google::protobuf::uint8* SerializeWithCachedSizesToArray(::google::protobuf::uint8* target) const;
    inline int GetCachedSize() const { return _cached_size_; }
private:
    ::google::protobuf::UnknownFieldSet _unknown_fields_;
    ::google::protobuf::uint32 _has_bits_[1];
    mutable int _cached_size_;
    ::google::protobuf::uint32 field_18_;   // 0x18
    ::google::protobuf::uint32 field_1c_;   // 0x1C
    ::google::protobuf::uint64 field_20_;   // 0x20
    ::google::protobuf::uint32 field_28_;   // 0x28
    ::google::protobuf::uint32 field_2c_;   // 0x2C
    ::google::protobuf::RepeatedPtrField< Message_1411E7AF0 > field_30_;   // 0x30
    ::google::protobuf::uint32 field_48_;   // 0x48
    bool field_4c_;   // 0x4C
    ::google::protobuf::uint64 field_50_;   // 0x50
    ::google::protobuf::RepeatedPtrField< Message_1411281E0 > field_58_;   // 0x58
    ::google::protobuf::string* field_70_;   // 0x70
    ::google::protobuf::RepeatedPtrField< Message_1411EA210_78 > field_78_;   // 0x78
    ::google::protobuf::RepeatedPtrField< ::google::protobuf::string > field_90_;   // 0x90
    ::google::protobuf::uint32 field_a8_;   // 0xA8
    ::google::protobuf::uint32 field_ac_;   // 0xAC
    ::google::protobuf::string* field_b0_;   // 0xB0
    ::google::protobuf::string* field_b8_;   // 0xB8
    ::google::protobuf::string* field_c0_;   // 0xC0
    ::google::protobuf::uint32 field_c8_;   // 0xC8
};

// 0x00000001411EA210
::google::protobuf::uint8* Message_1411EA210::SerializeWithCachedSizesToArray(
    ::google::protobuf::uint8* target) const {
  // optional uint32 field_18 = 1;
  if (has_field_18()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(1, this->field_18(), target);
  }

  // optional uint32 field_1c = 2;
  if (has_field_1c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(2, this->field_1c(), target);
  }

  // optional uint32 field_28 = 3;
  if (has_field_28()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(3, this->field_28(), target);
  }

  // optional uint64 field_20 = 4;
  if (has_field_20()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt64ToArray(4, this->field_20(), target);
  }

  // optional uint32 field_2c = 5;
  if (has_field_2c()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(5, this->field_2c(), target);
  }

  // optional uint32 field_48 = 6;
  if (has_field_48()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteUInt32ToArray(6, this->field_48(), target);
  }

  // repeated .Message_1411E7AF0 field_30 = 7;
  for (int i = 0; i < this->field_30_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        7, this->field_30(i), target);
  }

  // optional uint64 field_50 = 8;
  if (has_field_50()) {
    target = ::google::protobuf::internal::Inline_WriteUInt64ToArray(8, this->field_50(), target);
  }

  // optional bool field_4c = 9;
  if (has_field_4c()) {
    target = ::google::protobuf::internal::Inline_WriteBoolToArray(9, this->field_4c(), target);
  }

  // repeated .Message_1411281E0 field_58 = 10;
  for (int i = 0; i < this->field_58_size(); i++) {
    target = ::google::protobuf::internal::WriteMessage_141128110(
        10, this->field_58(i), target);
  }

  // optional fixed32 field_a8 = 11;
  if (has_field_a8()) {
    target = ::google::protobuf::internal::Inline_WriteFixed32ToArray(11, this->field_a8(), target);
  }

  // optional string field_70 = 13;
  if (has_field_70()) {
    target = ::google::protobuf::internal::WireFormatLite_WriteStringToArray(13, this->field_70(), target);
  }

  // repeated .Message_1411EA210_78 field_78 = 14;
  for (int i = 0; i < this->field_78_size(); i++) {
    target = ::google::protobuf::internal::WireFormatLite::WriteMessageNoVirtualToArray(
        14, this->field_78(i), target);
  }

  // repeated string field_90 = 15;
  for (int i = 0; i < this->field_90_size(); i++) {
    target = ::google::protobuf::internal::Inline_WriteStringToArray(15, this->field_90(i), target);
  }

  // optional string field_b0 = 16;
  if (has_field_b0()) {
    target = ::google::protobuf::internal::Inline_WriteStringToArray(16, this->field_b0(), target);
  }

  // optional string field_b8 = 17;
  if (has_field_b8()) {
    target = ::google::protobuf::internal::Inline_WriteStringToArray(17, this->field_b8(), target);
  }

  // optional uint32 field_ac = 18;
  if (has_field_ac()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(18, this->field_ac(), target);
  }

  // optional uint32 field_c8 = 19;
  if (has_field_c8()) {
    target = ::google::protobuf::internal::Inline_WriteUInt32ToArray(19, this->field_c8(), target);
  }

  // optional string field_c0 = 20;
  if (has_field_c0()) {
    target = ::google::protobuf::internal::Inline_WriteStringToArray(20, this->field_c0(), target);
  }

  if (!unknown_fields().empty()) {
    target = ::google::protobuf::internal::WireFormat::SerializeUnknownFieldsToArray(
        unknown_fields(), target);
  }
  return target;
}
